#include "ppc_decoder.h"

namespace PPCDecoder {

    bool decode(
        uint32_t word,
        PPCCore::Instruction& instruction
    ) {
        const uint32_t opcode = word >> 26;

        const uint32_t rd = (word >> 21) & 0x1F;
        const uint32_t ra = (word >> 16) & 0x1F;
        const uint32_t rb = (word >> 11) & 0x1F;

        if (opcode == 14) {
            int16_t immediate =
                static_cast<int16_t>(word & 0xFFFF);

            instruction = {
                PPCCore::Operation::AddImmediate,
                static_cast<uint8_t>(rd),
                static_cast<uint8_t>(ra),
                0,
                static_cast<uint32_t>(
                    static_cast<int32_t>(immediate)
                )
            };

            return true;
        }

        if (opcode == 31) {
            const uint32_t xo = (word >> 1) & 0x3FF;

            switch (xo) {
                case 266:
                    instruction = {
                        PPCCore::Operation::Add,
                        static_cast<uint8_t>(rd),
                        static_cast<uint8_t>(ra),
                        static_cast<uint8_t>(rb),
                        0
                    };
                    return true;

                case 40:
                    instruction = {
                        PPCCore::Operation::Subtract,
                        static_cast<uint8_t>(rd),
                        static_cast<uint8_t>(rb),
                        static_cast<uint8_t>(ra),
                        0
                    };
                    return true;

                case 28:
                    instruction = {
                        PPCCore::Operation::BitwiseAnd,
                        static_cast<uint8_t>(ra),
                        static_cast<uint8_t>(rd),
                        static_cast<uint8_t>(rb),
                        0
                    };
                    return true;

                case 444:
                    instruction = {
                        PPCCore::Operation::BitwiseOr,
                        static_cast<uint8_t>(ra),
                        static_cast<uint8_t>(rd),
                        static_cast<uint8_t>(rb),
                        0
                    };
                    return true;

                case 316:
                    instruction = {
                        PPCCore::Operation::BitwiseXor,
                        static_cast<uint8_t>(ra),
                        static_cast<uint8_t>(rd),
                        static_cast<uint8_t>(rb),
                        0
                    };
                    return true;

                default:
                    return false;
            }
        }

        return false;
    }

}
