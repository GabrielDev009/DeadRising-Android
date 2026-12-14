
#pragma once

#include <cstdint>
#include <cstddef>
#include <vector>

#include "ppc_core.h"

namespace ARM64Emitter {

    enum class Status {
        Success,
        UnsupportedOperation,
        InvalidRegister,
        ImmediateOutOfRange
    };

    struct EmitResult {
        Status status = Status::UnsupportedOperation;
        size_t emittedInstructions = 0;
    };

    EmitResult emitAddImmediate(
        const PPCCore::Instruction& instruction,
        std::vector<uint32_t>& output
    );

    EmitResult emitAdd(
        const PPCCore::Instruction& instruction,
        std::vector<uint32_t>& output
    );

    EmitResult emitSubtract(
        const PPCCore::Instruction& instruction,
        std::vector<uint32_t>& output
    );

    EmitResult emitBitwiseAnd(
        const PPCCore::Instruction& instruction,
        std::vector<uint32_t>& output
    );

}
