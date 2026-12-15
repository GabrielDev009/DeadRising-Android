
#include "ppc_core.h"
#include "guest_memory.h"

namespace PPCCore {

    bool evaluateBranchCondition(
        State& state,
        const Instruction& instruction,
        bool& shouldBranch
    ) {
        shouldBranch = false;

        if (instruction.operation != Operation::BranchConditional ||
            instruction.branchOption > 31 ||
            instruction.conditionBit > 31) {
            return false;
        }

        const uint8_t bo = instruction.branchOption;
        const uint8_t bi = instruction.conditionBit;

        // Verifica o contador CTR.
        bool ctrOk = true;

        if ((bo & 0x04) == 0) {
            --state.countRegister;

            const bool ctrNotZero =
                state.countRegister != 0;

            const bool invertCtr =
                (bo & 0x02) != 0;

            ctrOk = ctrNotZero != invertCtr;
        }

        // Verifica o bit correspondente do registrador CR.
        bool conditionOk = true;

        if ((bo & 0x10) == 0) {
            const uint32_t crBit =
                (state.conditionRegister >> (31 - bi)) & 1u;

            const bool expectedBit =
                (bo & 0x08) != 0;

            conditionOk = crBit == expectedBit;
        }

        shouldBranch = ctrOk && conditionOk;

        return true;
    }

    bool executeInternal(
        State& state,
        const Instruction& instruction,
        GuestMemory* memory
    ) {
        // Desvio incondicional.
        if (instruction.operation == Operation::Branch) {
            return true;
        }

        // Desvio condicional.
        if (instruction.operation == Operation::BranchConditional) {
            bool shouldBranch = false;

            return evaluateBranchCondition(
                state,
                instruction,
                shouldBranch
            );
        }

        // Validação dos registradores gerais.
        if (instruction.destination >= REGISTER_COUNT ||
            instruction.sourceA >= REGISTER_COUNT ||
            instruction.sourceB >= REGISTER_COUNT) {
            return false;
        }

        const bool memoryOperation =
            instruction.operation == Operation::LoadWord ||
            instruction.operation == Operation::StoreWord;

        if (memoryOperation && memory == nullptr) {
            return false;
        }

        const uint32_t a =
            state.registers[instruction.sourceA];

        const uint32_t b =
            state.registers[instruction.sourceB];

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
