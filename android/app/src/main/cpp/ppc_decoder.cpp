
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

            instruction = {};
            instruction.operation =
                PPCCore::Operation::AddImmediate;
            instruction.destination = rd;
            instruction.sourceA = ra;
            instruction.immediate =
                static_cast<uint32_t>(
                    static_cast<int32_t>(immediate)
                );

            return true;
        }

        // LWZ
        if (opcode == 32) {
            const int16_t displacement =
                static_cast<int16_t>(word & 0xFFFF);

            instruction = {};
            instruction.operation =
                PPCCore::Operation::LoadWord;
            instruction.destination = rd;
            instruction.sourceA = ra;
            instruction.immediate =
                static_cast<uint32_t>(
                    static_cast<int32_t>(displacement)
                );

            return true;
        }

        // STW
        if (opcode == 36) {
            const int16_t displacement =
                static_cast<int16_t>(word & 0xFFFF);

            instruction = {};
            instruction.operation =
                PPCCore::Operation::StoreWord;
            instruction.destination = rd;
            instruction.sourceA = ra;
            instruction.immediate =
                static_cast<uint32_t>(
                    static_cast<int32_t>(displacement)
                );

            return true;
        }

        // B: desvio incondicional
        if (opcode == 18) {
            uint32_t displacement = word & 0x03FFFFFC;

            if (displacement & 0x02000000) {
                displacement |= 0xFC000000;
            }

            instruction = {};
            instruction.operation = PPCCore::Operation::Branch;
            instruction.immediate = displacement;
            instruction.absoluteAddress =
                (word & 0x00000002) != 0;
            instruction.link =
                (word & 0x00000001) != 0;

            return true;
        }

        // BC: desvio condicional
        if (opcode == 16) {
            uint32_t displacement = word & 0x0000FFFC;

            if (displacement & 0x00008000) {
                displacement |= 0xFFFF0000;
            }

            instruction = {};
            instruction.operation =
                PPCCore::Operation::BranchConditional;

            instruction.branchOption =
                static_cast<uint8_t>((word >> 21) & 0x1F);

            instruction.conditionBit =
                static_cast<uint8_t>((word >> 16) & 0x1F);

            instruction.immediate = displacement;

            instruction.absoluteAddress =
                (word & 0x00000002) != 0;

            instruction.link =
                (word & 0x00000001) != 0;

            return true;
        }

        // Instruções do opcode 31
        if (opcode == 31) {
            const uint32_t xo = (word >> 1) & 0x3FF;

            switch (xo) {
                case 266:
                    instruction = {};
                    instruction.operation = PPCCore::Operation::Add;
                    instruction.destination = rd;
                    instruction.sourceA = ra;
                    instruction.sourceB = rb;
                    return true;

                case 40:
                    instruction = {};
                    instruction.operation =
                        PPCCore::Operation::Subtract;
                    instruction.destination = rd;
                    instruction.sourceA = rb;
                    instruction.sourceB = ra;
                    return true;

                case 28:
                    instruction = {};
                    instruction.operation =
                        PPCCore::Operation::BitwiseAnd;
                    instruction.destination = ra;
                    instruction.sourceA = rd;
                    instruction.sourceB = rb;
                    return true;

                case 444:
                    instruction = {};
                    instruction.operation =
                        PPCCore::Operation::BitwiseOr;
                    instruction.destination = ra;
                    instruction.sourceA = rd;
                    instruction.sourceB = rb;
                    return true;

                case 316:
                    instruction = {};
                    instruction.operation =
                        PPCCore::Operation::BitwiseXor;
                    instruction.destination = ra;
                    instruction.sourceA = rd;
                    instruction.sourceB = rb;
                    return true;

                default:
                    return false;
            }
        }

        return false;
    }

}
