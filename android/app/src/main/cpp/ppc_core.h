
#pragma once

#include <cstdint>

namespace PPCCore {

    constexpr int REGISTER_COUNT = 32;

    enum class Operation {
        Add,
        Subtract,
        BitwiseAnd,
        BitwiseOr,
        BitwiseXor,
        LoadImmediate,
        AddImmediate
    };

    struct Instruction {
        Operation operation;
        uint8_t destination;
        uint8_t sourceA;
        uint8_t sourceB;
        uint32_t immediate;
    };

    struct State {
        uint32_t registers[REGISTER_COUNT]{};
    };

    bool execute(State& state, const Instruction& instruction);
}
