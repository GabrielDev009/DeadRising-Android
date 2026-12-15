
#include "block_translator.h"
#include "arm64_emitter.h"

#include <cstdint>

namespace BlockTranslator {

namespace {

bool calculateBranchTarget(
    const StaticRecompiler::GuestInstruction& instruction,
    uint32_t& target
) {
    if (instruction.decoded.operation !=
        PPCCore::Operation::Branch) {
        return false;
    }

    if (instruction.decoded.absoluteAddress) {
        target = instruction.decoded.immediate;
        return true;
    }

    const int64_t displacement =
        static_cast<int32_t>(instruction.decoded.immediate);

    const int64_t calculated =
        static_cast<int64_t>(instruction.guestAddress) +
        displacement;

    if (calculated < 0 ||
        calculated > 0xFFFFFFFFLL) {
        return false;
    }

    target = static_cast<uint32_t>(calculated);
    return true;
}

bool findBlockByAddress(
    const std::vector<TranslatedBlock>& blocks,
    uint32_t address,
    size_t& index
) {
    for (size_t i = 0; i < blocks.size(); ++i) {
        if (blocks[i].guestStartAddress == address) {
            index = i;
            return true;
        }
    }

    return false;
}

}

TranslationResult translate(
    const StaticRecompiler::AnalysisResult& analysis
) {
    TranslationResult result{};

    if (analysis.status != StaticRecompiler::Status::Success) {
        result.failureGuestAddress = analysis.failureAddress;

        switch (analysis.status) {
            case StaticRecompiler::Status::EmptyInput:
                result.status = Status::EmptyInput;
                break;

            case StaticRecompiler::Status::UnsupportedInstruction:
                result.status = Status::UnsupportedGuestInstruction;
                break;

            case StaticRecompiler::Status::InvalidAddress:
                result.status = Status::InvalidAnalysisAddress;
                break;

            case StaticRecompiler::Status::InstructionLimitReached:
                result.status = Status::InstructionLimitReached;
                break;

            default:
                result.status = Status::InvalidInstruction;
                break;
        }

        return result;
    }

    if (analysis.blocks.empty()) {
        result.status = Status::EmptyInput;
        return result;
    }

    for (size_t blockIndex = 0;
         blockIndex < analysis.blocks.size();
         ++blockIndex) {

        const auto& block = analysis.blocks[blockIndex];

        if (block.instructions.empty()) {
            result.status = Status::EmptyInput;
            result.failedBlock = blockIndex;
            return result;
        }

        TranslatedBlock translatedBlock{};

        translatedBlock.guestStartAddress =
            block.guestStartAddress;

        translatedBlock.arm64CodeOffset =
            result.arm64Code.size();

        translatedBlock.endsWithBranch =
            block.endsWithBranch;

        for (size_t instructionIndex = 0;
             instructionIndex < block.instructions.size();
             ++instructionIndex) {

            const auto& guest = block.instructions[instructionIndex];

            if (guest.decoded.operation ==
                PPCCore::Operation::Branch) {

                if (instructionIndex + 1 !=
                    block.instructions.size()) {

                    result.status = Status::InvalidInstruction;
                    result.failedBlock = blockIndex;
                    result.failedInstruction = instructionIndex;
                    result.failureGuestAddress = guest.guestAddress;
                    return result;
                }

                uint32_t targetAddress = 0;

                if (!calculateBranchTarget(
                        guest,
                        targetAddress
                    )) {

                    result.status = Status::InvalidAnalysisAddress;
                    result.failedBlock = blockIndex;
                    result.failedInstruction = instructionIndex;
                    result.failureGuestAddress = guest.guestAddress;
                    return result;
                }

                translatedBlock.hasBranch = true;
                translatedBlock.branchTargetGuestAddress =
                    targetAddress;

                translatedBlock.branchUsesLinkRegister =
                    guest.decoded.link;

                // O desvio é contabilizado, mas ainda não gera
                // uma instrução de salto ARM64 executável.
                ++translatedBlock.translatedInstructions;
                ++result.translatedInstructions;

                continue;
            }

            std::vector<uint32_t> generated;
            ARM64Emitter::EmitResult emitted{};

            switch (guest.decoded.operation) {
                case PPCCore::Operation::AddImmediate:
                    emitted = ARM64Emitter::emitAddImmediate(
                        guest.decoded, generated
                    );
                    break;

                case PPCCore::Operation::Add:
                    emitted = ARM64Emitter::emitAdd(
                        guest.decoded, generated
                    );
                    break;

                case PPCCore::Operation::Subtract:
                    emitted = ARM64Emitter::emitSubtract(
                        guest.decoded, generated
                    );
                    break;

                case PPCCore::Operation::BitwiseAnd:
                    emitted = ARM64Emitter::emitBitwiseAnd(
                        guest.decoded, generated
                    );
                    break;

                default:
                    result.status = Status::UnsupportedOperation;
                    result.failedBlock = blockIndex;
                    result.failedInstruction = instructionIndex;
                    result.failureGuestAddress = guest.guestAddress;
                    return result;
            }

            if (emitted.status != ARM64Emitter::Status::Success ||
                emitted.emittedInstructions != generated.size()) {

                result.status =
                    emitted.status == ARM64Emitter::Status::InvalidRegister
                        ? Status::InvalidInstruction
                        : Status::UnsupportedOperation;

                result.failedBlock = blockIndex;
                result.failedInstruction = instructionIndex;
                result.failureGuestAddress = guest.guestAddress;
                return result;
            }

            result.arm64Code.insert(
                result.arm64Code.end(),
                generated.begin(),
                generated.end()
            );

            ++translatedBlock.translatedInstructions;
            ++result.translatedInstructions;
        }

        if (translatedBlock.endsWithBranch !=
            translatedBlock.hasBranch) {

            result.status = Status::InvalidInstruction;
            result.failedBlock = blockIndex;
            result.failureGuestAddress =
                block.instructions.back().guestAddress;
            return result;
        }

        translatedBlock.arm64CodeSize =
            result.arm64Code.size() -
            translatedBlock.arm64CodeOffset;

        result.blocks.push_back(translatedBlock);
    }

    // Resolve os destinos dos desvios entre blocos.
    for (size_t blockIndex = 0;
         blockIndex < result.blocks.size();
         ++blockIndex) {

        auto& block = result.blocks[blockIndex];

        if (!block.hasBranch) {
            continue;
        }

        if (!findBlockByAddress(
                result.blocks,
                block.branchTargetGuestAddress,
                block.branchTargetBlockIndex
            )) {

            result.status = Status::InvalidAnalysisAddress;
            result.failedBlock = blockIndex;
            result.failureGuestAddress =
                block.branchTargetGuestAddress;
            return result;
        }
    }

    result.status = Status::Success;
    return result;
}

}
