
#pragma once

#include <cstdint>
#include <cstddef>
#include <vector>

#include "ppc_core.h"

namespace StaticRecompiler {

    struct GuestInstruction {
        uint32_t guestAddress = 0;
        uint32_t rawInstruction = 0;
        PPCCore::Instruction decoded{};
    };

    struct TranslationBlock {
        uint32_t guestStartAddress = 0;
        std::vector<GuestInstruction> instructions;
        bool endsWithBranch = false;
    };

    enum class Status {
        Success,
        EmptyInput,
        UnsupportedInstruction,
        InvalidAddress,
        InstructionLimitReached
    };

    struct AnalysisResult {
        Status status = Status::EmptyInput;

        std::vector<TranslationBlock> blocks;

        size_t translatedInstructions = 0;

        uint32_t failureAddress = 0;
    };

    AnalysisResult analyze(
        const std::vector<uint32_t>& guestCode,
        uint32_t guestBaseAddress,
        size_t instructionLimit
    );

}
