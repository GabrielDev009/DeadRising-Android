
#pragma once

#include <cstdint>
#include "ppc_core.h"

class GuestMemory;

namespace PPCExecutor {

    bool executeInstruction(
        PPCCore::State& state,
        uint32_t instructionWord
    );

    bool executeInstruction(
        PPCCore::State& state,
        uint32_t instructionWord,
        GuestMemory& memory
    );

}
