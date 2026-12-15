
#pragma once

#include <cstdint>
#include <cstddef>
#include <vector>

#include "static_recompiler.h"

namespace BlockTranslator {

    enum class Status {
        Success,
        EmptyInput,
        UnsupportedOperation,
        InvalidInstruction,
        InvalidAnalysisAddress,
        InstructionLimitReached,
        UnsupportedGuestInstruction
    };

    struct TranslatedBlock {
        uint32_t guestStartAddress = 0;
        size_t arm64CodeOffset = 0;
        size_t arm64CodeSize = 0;
        size_t translatedInstructions = 0;
        bool endsWithBranch = false;

        bool hasBranch = false;
        uint32_t branchTargetGuestAddress = 0;
        size_t branchTargetBlockIndex = 0;
        bool branchUsesLinkRegister = false;
    };

    struct TranslationResult {
        Status status = Status::EmptyInput;

        std::vector<uint32_t> arm64Code;
        std::vector<TranslatedBlock> blocks;

        size_t translatedInstructions = 0;
        size_t failedBlock = 0;
        size_t failedInstruction = 0;

        uint32_t failureGuestAddress = 0;
    };

    TranslationResult translate(
        const StaticRecompiler::AnalysisResult& analysis
    );

}
