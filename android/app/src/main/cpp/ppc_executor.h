
#pragma once

#include <cstdint>
#include "ppc_core.h"

namespace PPCExecutor {

    bool executeInstruction(
        PPCCore::State& state,
        uint32_t instructionWord
    );

}
