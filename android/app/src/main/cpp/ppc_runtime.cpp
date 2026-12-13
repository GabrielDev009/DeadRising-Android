
#include "ppc_runtime.h"
#include "ppc_executor.h"
#include "ppc_decoder.h"
#include "guest_memory.h"

namespace PPCRuntime {

    static RunResult runInternal(
        RuntimeState& runtime,
        const std::vector<uint32_t>& program,
        uint64_t instructionLimit,
        GuestMemory* memory
    ) {
        uint64_t executed = 0;

        const uint64_t programSize =
            static_cast<uint64_t>(program.size()) * 4ULL;

        while (runtime.pc < programSize) {

            if (executed >= instructionLimit) {
                return {
                    RunStatus::InstructionLimitReached,
                    executed
                };
            }

            if (runtime.pc % 4 != 0) {
                return {
                    RunStatus::InvalidBranchTarget,
                    executed
                };
            }

            const uint32_t index = runtime.pc / 4;
            const uint32_t instructionWord = program[index];

            PPCCore::Instruction instruction{};

            if (!PPCDecoder::decode(
                instructionWord,
                instruction
            )) {
                return {
                    RunStatus::InvalidInstruction,
                    executed
                };
            }

            const bool memoryOperation =
                instruction.operation == PPCCore::Operation::LoadWord ||
                instruction.operation == PPCCore::Operation::StoreWord;

            if (memoryOperation && memory == nullptr) {
                return {
                    RunStatus::MemoryAccessFault,
                    executed
                };
            }

            const uint32_t currentPC = runtime.pc;

            bool success = false;

            if (memory != nullptr) {
                success = PPCExecutor::executeInstruction(
                    runtime.cpu,
                    instructionWord,
                    *memory
                );
            } else {
                success = PPCExecutor::executeInstruction(
                    runtime.cpu,
                    instructionWord
                );
            }

            if (!success) {
                return {
                    memoryOperation
                        ? RunStatus::MemoryAccessFault
                        : RunStatus::InvalidInstruction,
                    executed
                };
            }

            if (instruction.operation ==
                PPCCore::Operation::Branch) {

                if (instruction.link) {
                    runtime.cpu.linkRegister = currentPC + 4;
                }

                const int32_t displacement =
                    static_cast<int32_t>(instruction.immediate);

                const int64_t target =
                    instruction.absoluteAddress
                    ? static_cast<int64_t>(displacement)
                    : static_cast<int64_t>(currentPC) + displacement;

                if (target < 0 ||
                    target > static_cast<int64_t>(programSize) ||
                    target % 4 != 0) {

                    return {
                        RunStatus::InvalidBranchTarget,
                        executed
                    };
                }

                runtime.pc = static_cast<uint32_t>(target);

            } else {
                runtime.pc += 4;
            }

            runtime.executedInstructions++;
            executed++;
        }

        return {
            RunStatus::Completed,
            executed
        };
    }

    RunResult run(
        RuntimeState& runtime,
        const std::vector<uint32_t>& program,
        uint64_t instructionLimit
    ) {
        return runInternal(
            runtime,
            program,
            instructionLimit,
            nullptr
        );
    }

    RunResult run(
        RuntimeState& runtime,
        const std::vector<uint32_t>& program,
        uint64_t instructionLimit,
        GuestMemory& memory
    ) {
        return runInternal(
            runtime,
            program,
            instructionLimit,
            &memory
        );
    }

}
