#pragma once

#include <cstdint>
#include "ppc_core.h"

namespace PPCDecoder {

    bool decode(
        uint32_t instructionWord,
        PPCCore::Instruction& instruction
    );

}
