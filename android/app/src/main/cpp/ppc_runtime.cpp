
#include "ppc_runtime.h"
#include "ppc_executor.h"

namespace PPCRuntime {

    RunResult run(
        RuntimeState& runtime,
        const std::vector<uint32_t>& program,
        uint64_t instructionLimit
    ) {
        uint64_t executed = 0;

        while (runtime.pc < program.size() * 4ULL) {

            if (executed >= instructionLimit) {
                return {
                    RunStatus::InstructionLimitReached,
                    executed
                };
            }

            if (runtime.pc % 4 != 0) {
                return {
                    RunStatus::InvalidInstruction,
                    executed
                };
            }

            const uint32_t index = runtime.pc / 4;

            const uint32_t instruction = program[index];

            if (!PPCExecutor::executeInstruction(
                runtime.cpu,
                instruction
            )) {
                return {
                    RunStatus::InvalidInstruction,
                    executed
                };
            }

            runtime.pc += 4;
            runtime.executedInstructions++;
            executed++;
        }

        return {
            RunStatus::Completed,
            executed
        };
    }

}
