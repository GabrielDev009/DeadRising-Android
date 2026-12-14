
#include "arm64_emitter.h"

namespace ARM64Emitter {

    namespace {
        constexpr uint32_t GUEST_REGISTER_BASE = 28;
        constexpr uint32_t TEMP_REGISTER = 16;

        uint32_t encodeLoad(
            uint32_t destination,
            uint32_t guestRegister
        ) {
            return 0xB9400000u |
                   (guestRegister << 10) |
                   (GUEST_REGISTER_BASE << 5) |
                   destination;
        }

        uint32_t encodeStore(
            uint32_t source,
            uint32_t guestRegister
        ) {
            return 0xB9000000u |
                   (guestRegister << 10) |
                   (GUEST_REGISTER_BASE << 5) |
                   source;
        }
    }

    EmitResult emitAddImmediate(
        const PPCCore::Instruction& instruction,
        std::vector<uint32_t>& output
    ) {
        if (instruction.operation !=
            PPCCore::Operation::AddImmediate) {
            return {
                Status::UnsupportedOperation,
                0
            };
        }

        if (instruction.destination >= PPCCore::REGISTER_COUNT ||
            instruction.sourceA >= PPCCore::REGISTER_COUNT) {
            return {
                Status::InvalidRegister,
                0
            };
        }

        const int32_t immediate =
            static_cast<int32_t>(instruction.immediate);

        const uint32_t magnitude =
            immediate < 0
                ? static_cast<uint32_t>(
                    -static_cast<int64_t>(immediate))
                : static_cast<uint32_t>(immediate);

        if (magnitude > 4095) {
            return {
                Status::ImmediateOutOfRange,
                0
            };
        }

        // RA = 0 no PowerPC significa usar zero,
        // não carregar o conteúdo do registrador r0.
        if (instruction.sourceA == 0) {
            output.push_back(0x2A1F03F0u);
        } else {
            output.push_back(
                encodeLoad(
                    TEMP_REGISTER,
                    instruction.sourceA
                )
            );
        }

        const uint32_t arithmeticOpcode =
            immediate < 0
                ? 0x51000000u
                : 0x11000000u;

        output.push_back(
            arithmeticOpcode |
            (magnitude << 10) |
            (TEMP_REGISTER << 5) |
            TEMP_REGISTER
        );

        output.push_back(
            encodeStore(
                TEMP_REGISTER,
                instruction.destination
            )
        );

        return {
            Status::Success,
            3
        };
    }

}
