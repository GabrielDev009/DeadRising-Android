
#include "ppc_decoder.h"

namespace PPCDecoder {

    bool decode(
        uint32_t word,
        PPCCore::Instruction& instruction
    ) {
        const uint32_t opcode = word >> 26;

        const uint8_t rd = (word >> 21) & 0x1F;
        const uint8_t ra = (word >> 16) & 0x1F;
        const uint8_t rb = (word >> 11) & 0x1F;

        // ADDI
        if (opcode == 14) {
            const int16_t immediate =
                static_cast<int16_t>(word & 0xFFFF);

            instruction = {
                PPCCore::Operation::AddImmediate,
                rd,
                ra,
                0,
                static_cast<uint32_t>(
                    static_cast<int32_t>(immediate)
                )
            };

            return true;
        }

        // Unconditional Branch (b)
        if (opcode == 18) {
            uint32_t displacement = word & 0x03FFFFFC;

            // Sign extension: 26-bit displacement
            if (displacement & 0x02000000) {
                displacement |= 0xFC000000;
            }

            instruction = {
                PPCCore::Operation::Branch,
                0,
                0,
                0,
                displacement,
                (word & 0x00000002) != 0,
                (word & 0x00000001) != 0
            };

            return true;
        }

        // Integer operations
        if (opcode == 31) {
            const uint32_t xo = (word >> 1) & 0x3FF;

            switch (xo) {
                case 266:
                    instruction = {
                        PPCCore::Operation::Add,
                        rd, ra, rb, 0
                    };
                    return true;

                case 40:
                    instruction = {
                        PPCCore::Operation::Subtract,
                        rd, rb, ra, 0
                    };
                    return true;

                case 28:
                    instruction = {
                        PPCCore::Operation::BitwiseAnd,
                        ra, rd, rb, 0
                    };
                    return true;

                case 444:
                    instruction = {
                        PPCCore::Operation::BitwiseOr,
                        ra, rd, rb, 0
                    };
                    return true;

                case 316:
                    instruction = {
                        PPCCore::Operation::BitwiseXor,
                        ra, rd, rb, 0
                    };
                    return true;

                default:
                    return false;
            }
        }

        return false;
    }

}
