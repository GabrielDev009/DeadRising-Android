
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
        Operation operation;
        uint8_t destination;
        uint8_t sourceA;
        uint8_t sourceB;
        uint32_t immediate;
        bool absoluteAddress = false;
        bool link = false;
    };

    struct State {
        uint32_t registers[REGISTER_COUNT]{};
        uint32_t linkRegister = 0;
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
