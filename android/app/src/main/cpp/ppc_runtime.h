
#pragma once

#include <cstdint>
#include <vector>

#include "ppc_core.h"

namespace PPCRuntime {

    struct RuntimeState {
        PPCCore::State cpu{};
        uint32_t pc = 0;
        uint64_t executedInstructions = 0;
    };

    enum class RunStatus {
        Completed,
        InvalidInstruction,
        InstructionLimitReached,
        InvalidBranchTarget
    };

    struct RunResult {
        RunStatus status;
        uint64_t executed;
    };

    RunResult run(
        RuntimeState& runtime,
        const std::vector<uint32_t>& program,
        uint64_t instructionLimit
    );

}
