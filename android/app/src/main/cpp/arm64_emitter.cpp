
#include "arm64_emitter.h"

namespace ARM64Emitter {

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

        const uint32_t sourceRegister =
            instruction.sourceA == 0
                ? 31u
                : static_cast<uint32_t>(instruction.sourceA);

        const uint32_t destinationRegister =
            static_cast<uint32_t>(instruction.destination);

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

        const bool subtract = immediate < 0;

        const uint32_t baseOpcode =
            subtract ? 0xD1000000u : 0x91000000u;

        const uint32_t encodedInstruction =
            baseOpcode |
            (magnitude << 10) |
            (sourceRegister << 5) |
            destinationRegister;

        output.push_back(encodedInstruction);

        return {
            Status::Success,
            1
        };
    }

}
