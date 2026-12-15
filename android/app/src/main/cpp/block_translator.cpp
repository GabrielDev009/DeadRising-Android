
#include "block_translator.h"
#include "arm64_emitter.h"

namespace BlockTranslator {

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

        translatedBlock.arm64CodeSize =
            result.arm64Code.size() -
            translatedBlock.arm64CodeOffset;

        result.blocks.push_back(translatedBlock);
    }

    result.status = Status::Success;
    return result;
}

}
