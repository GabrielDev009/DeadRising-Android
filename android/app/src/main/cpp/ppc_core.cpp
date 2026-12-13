
#include "ppc_core.h"
#include "guest_memory.h"

namespace PPCCore {

    bool executeInternal(
        State& state,
        const Instruction& instruction,
        GuestMemory* memory
    ) {
        const bool isBranch =
            instruction.operation == Operation::Branch;

        if (!isBranch &&
            (instruction.destination >= REGISTER_COUNT ||
             instruction.sourceA >= REGISTER_COUNT ||
             instruction.sourceB >= REGISTER_COUNT)) {
            return false;
        }

        const bool memoryOperation =
            instruction.operation == Operation::LoadWord ||
            instruction.operation == Operation::StoreWord;

        if (memoryOperation && memory == nullptr) {
            return false;
        }

        uint32_t a = state.registers[instruction.sourceA];
        uint32_t b = state.registers[instruction.sourceB];

        switch (instruction.operation) {

            case Operation::Add:
                state.registers[instruction.destination] = a + b;
                break;

            case Operation::Subtract:
                state.registers[instruction.destination] = a - b;
                break;

            case Operation::BitwiseAnd:
                state.registers[instruction.destination] = a & b;
                break;

            case Operation::BitwiseOr:
                state.registers[instruction.destination] = a | b;
                break;

            case Operation::BitwiseXor:
                state.registers[instruction.destination] = a ^ b;
                break;

            case Operation::LoadImmediate:
                state.registers[instruction.destination] =
                    instruction.immediate;
                break;

            case Operation::AddImmediate:
                state.registers[instruction.destination] =
                    (instruction.sourceA == 0 ? 0 : a) +
                    instruction.immediate;
                break;

            case Operation::LoadWord: {
                const uint32_t base =
                    instruction.sourceA == 0 ? 0 : a;

                const uint32_t address =
                    base + instruction.immediate;

                uint32_t value = 0;

                if (!memory->read32(address, value)) {
                    return false;
                }

                state.registers[instruction.destination] = value;
                break;
            }

            case Operation::StoreWord: {
                const uint32_t base =
                    instruction.sourceA == 0 ? 0 : a;

                const uint32_t address =
                    base + instruction.immediate;

                const uint32_t value =
                    state.registers[instruction.destination];

                if (!memory->write32(address, value)) {
                    return false;
                }

                break;
            }

            case Operation::Branch:
                break;

            case Operation::BranchConditional:
                return false;

            default:
                return false;
        }

        return true;
    }

    bool execute(
        State& state,
        const Instruction& instruction
    ) {
        return executeInternal(state, instruction, nullptr);
    }

    bool execute(
        State& state,
        const Instruction& instruction,
        GuestMemory& memory
    ) {
        return executeInternal(state, instruction, &memory);
    }

}
