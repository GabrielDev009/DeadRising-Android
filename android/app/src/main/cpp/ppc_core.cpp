
#include "ppc_core.h"

namespace PPCCore {

    bool execute(State& state, const Instruction& instruction) {

        if (instruction.destination >= REGISTER_COUNT ||
            instruction.sourceA >= REGISTER_COUNT ||
            instruction.sourceB >= REGISTER_COUNT) {

            if (instruction.operation != Operation::Branch) {
                return false;
            }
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
                    a + instruction.immediate;
                break;

            case Operation::Branch:
                break;

            case Operation::BranchConditional:
                return false;

            default:
                return false;
        }

        return true;
    }
}
