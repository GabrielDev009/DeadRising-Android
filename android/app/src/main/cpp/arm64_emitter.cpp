
#include "arm64_emitter.h"

namespace ARM64Emitter {

    namespace {
        constexpr uint32_t GUEST_REGISTER_BASE = 28;
        constexpr uint32_t TEMP_REGISTER_A = 16;
        constexpr uint32_t TEMP_REGISTER_B = 17;

        uint32_t encodeLoad(uint32_t destination, uint32_t guestRegister) {
            return 0xB9400000u |
                   (guestRegister << 10) |
                   (GUEST_REGISTER_BASE << 5) |
                   destination;
        }

        uint32_t encodeStore(uint32_t source, uint32_t guestRegister) {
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
        if (instruction.operation != PPCCore::Operation::AddImmediate)
            return {Status::UnsupportedOperation, 0};

        if (instruction.destination >= PPCCore::REGISTER_COUNT ||
            instruction.sourceA >= PPCCore::REGISTER_COUNT)
            return {Status::InvalidRegister, 0};

        const int32_t immediate =
            static_cast<int32_t>(instruction.immediate);

        const uint32_t magnitude =
            immediate < 0
                ? static_cast<uint32_t>(-static_cast<int64_t>(immediate))
                : static_cast<uint32_t>(immediate);

        if (magnitude > 4095)
            return {Status::ImmediateOutOfRange, 0};

        if (instruction.sourceA == 0)
            output.push_back(0x2A1F03F0u);
        else
            output.push_back(
                encodeLoad(TEMP_REGISTER_A, instruction.sourceA)
            );

        const uint32_t opcode =
            immediate < 0 ? 0x51000000u : 0x11000000u;

        output.push_back(
            opcode | (magnitude << 10) |
            (TEMP_REGISTER_A << 5) | TEMP_REGISTER_A
        );

        output.push_back(
            encodeStore(TEMP_REGISTER_A, instruction.destination)
        );

        return {Status::Success, 3};
    }

    EmitResult emitAdd(
        const PPCCore::Instruction& instruction,
        std::vector<uint32_t>& output
    ) {
        if (instruction.operation != PPCCore::Operation::Add)
            return {Status::UnsupportedOperation, 0};

        if (instruction.destination >= PPCCore::REGISTER_COUNT ||
            instruction.sourceA >= PPCCore::REGISTER_COUNT ||
            instruction.sourceB >= PPCCore::REGISTER_COUNT)
            return {Status::InvalidRegister, 0};

        output.push_back(encodeLoad(TEMP_REGISTER_A, instruction.sourceA));
        output.push_back(encodeLoad(TEMP_REGISTER_B, instruction.sourceB));

        output.push_back(
            0x0B000000u |
            (TEMP_REGISTER_B << 16) |
            (TEMP_REGISTER_A << 5) |
            TEMP_REGISTER_A
        );

        output.push_back(
            encodeStore(TEMP_REGISTER_A, instruction.destination)
        );

        return {Status::Success, 4};
    }

    EmitResult emitSubtract(
        const PPCCore::Instruction& instruction,
        std::vector<uint32_t>& output
    ) {
        if (instruction.operation != PPCCore::Operation::Subtract)
            return {Status::UnsupportedOperation, 0};

        if (instruction.destination >= PPCCore::REGISTER_COUNT ||
            instruction.sourceA >= PPCCore::REGISTER_COUNT ||
            instruction.sourceB >= PPCCore::REGISTER_COUNT)
            return {Status::InvalidRegister, 0};

        output.push_back(encodeLoad(TEMP_REGISTER_A, instruction.sourceA));
        output.push_back(encodeLoad(TEMP_REGISTER_B, instruction.sourceB));

        output.push_back(
            0x4B000000u |
            (TEMP_REGISTER_B << 16) |
            (TEMP_REGISTER_A << 5) |
            TEMP_REGISTER_A
        );

        output.push_back(
            encodeStore(TEMP_REGISTER_A, instruction.destination)
        );

        return {Status::Success, 4};
    }

    EmitResult emitBitwiseAnd(
        const PPCCore::Instruction& instruction,
        std::vector<uint32_t>& output
    ) {
        if (instruction.operation != PPCCore::Operation::BitwiseAnd)
            return {Status::UnsupportedOperation, 0};

        if (instruction.destination >= PPCCore::REGISTER_COUNT ||
            instruction.sourceA >= PPCCore::REGISTER_COUNT ||
            instruction.sourceB >= PPCCore::REGISTER_COUNT)
            return {Status::InvalidRegister, 0};

        output.push_back(encodeLoad(TEMP_REGISTER_A, instruction.sourceA));
        output.push_back(encodeLoad(TEMP_REGISTER_B, instruction.sourceB));

        // AND W16, W16, W17
        output.push_back(
            0x0A000000u |
            (TEMP_REGISTER_B << 16) |
            (TEMP_REGISTER_A << 5) |
            TEMP_REGISTER_A
        );

        output.push_back(
            encodeStore(TEMP_REGISTER_A, instruction.destination)
        );

        return {Status::Success, 4};
    }

}
