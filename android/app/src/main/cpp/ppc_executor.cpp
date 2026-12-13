
#include "ppc_executor.h"
#include "ppc_decoder.h"

namespace PPCExecutor {

    bool executeInstruction(
        PPCCore::State& state,
        uint32_t instructionWord
    ) {
        PPCCore::Instruction instruction{};

        if (!PPCDecoder::decode(
            instructionWord,
            instruction
        )) {
            return false;
        }

        return PPCCore::execute(
            state,
            instruction
        );
    }

}
