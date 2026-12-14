
#include "block_translator.h"
#include "arm64_emitter.h"

namespace BlockTranslator {

TranslationResult translate(
    const StaticRecompiler::AnalysisResult& analysis
) {
    TranslationResult result{};

    if (analysis.status != StaticRecompiler::Status::Success) {
        result.status = Status::InvalidInstruction;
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
                return result;
            }

            result.arm64Code.insert(
                result.arm64Code.end(),
                generated.begin(),
                generated.end()
            );

            ++result.translatedInstructions;
        }
    }

    result.status = Status::Success;
    return result;
}

}
