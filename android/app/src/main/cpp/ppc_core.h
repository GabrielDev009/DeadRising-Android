
#pragma once

#include <cstdint>

class GuestMemory;

namespace PPCCore {

    constexpr int REGISTER_COUNT = 32;

    enum class Operation {
        Add,
        Subtract,
        BitwiseAnd,
        BitwiseOr,
        BitwiseXor,
        LoadImmediate,
        AddImmediate,
        LoadWord,
        StoreWord,
        Branch,
        BranchConditional
    };

    struct Instruction {
        Operation operation{};
        uint8_t destination = 0;
        uint8_t sourceA = 0;
        uint8_t sourceB = 0;

        uint32_t immediate = 0;

        bool absoluteAddress = false;
        bool link = false;

        // Campos específicos de desvios condicionais PowerPC.
        uint8_t branchOption = 0;
        uint8_t conditionBit = 0;
    };

    struct State {
        uint32_t registers[REGISTER_COUNT]{};

        uint32_t linkRegister = 0;

        // Registrador de condições PowerPC.
        uint32_t conditionRegister = 0;
    };

    bool execute(
        State& state,
        const Instruction& instruction
    );

    bool execute(
        State& state,
        const Instruction& instruction,
        GuestMemory& memory
    );

}
