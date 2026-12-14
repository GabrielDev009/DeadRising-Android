
#pragma once

#include <cstdint>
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

}
