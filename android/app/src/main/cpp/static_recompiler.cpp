
#include "static_recompiler.h"

#include "ppc_decoder.h"

#include <algorithm>
#include <limits>
#include <vector>

namespace StaticRecompiler {

namespace {

bool calculateBranchTarget(
    const GuestInstruction& instruction,
    uint32_t& target
) {
    if (instruction.decoded.operation != PPCCore::Operation::Branch) {
        return false;
    }

    if (instruction.decoded.absoluteAddress) {
        target = instruction.decoded.immediate;
    } else {
        target = instruction.guestAddress +
                 instruction.decoded.immediate;
    }

    return true;
}

}

AnalysisResult analyze(
    const std::vector<uint32_t>& guestCode,
    uint32_t guestBaseAddress,
    size_t instructionLimit
) {
    AnalysisResult result{};

    if (guestCode.empty()) {
        result.status = Status::EmptyInput;
        return result;
    }

    if (guestCode.size() > instructionLimit) {
        result.status = Status::InstructionLimitReached;
        return result;
    }

    const uint64_t codeSize =
        static_cast<uint64_t>(guestCode.size()) * 4;

    const uint64_t codeEnd =
        static_cast<uint64_t>(guestBaseAddress) + codeSize;

    if (codeEnd > (uint64_t{1} << 32)) {
        result.status = Status::InvalidAddress;
        result.failureAddress = guestBaseAddress;
        return result;
    }

    std::vector<GuestInstruction> decodedInstructions;
    decodedInstructions.reserve(guestCode.size());

    for (size_t i = 0; i < guestCode.size(); ++i) {
        const uint32_t address =
            guestBaseAddress + static_cast<uint32_t>(i * 4);

        GuestInstruction guestInstruction{};
        guestInstruction.guestAddress = address;
        guestInstruction.rawInstruction = guestCode[i];

        if (!PPCDecoder::decode(
                guestCode[i],
                guestInstruction.decoded
            )) {
            result.status = Status::UnsupportedInstruction;
            result.failureAddress = address;
            return result;
        }

        decodedInstructions.push_back(guestInstruction);
    }

    std::vector<bool> blockStarts(guestCode.size(), false);
    blockStarts[0] = true;

    for (size_t i = 0; i < decodedInstructions.size(); ++i) {
        const GuestInstruction& instruction =
            decodedInstructions[i];

        uint32_t target = 0;

        if (!calculateBranchTarget(instruction, target)) {
            continue;
        }

        if (target < guestBaseAddress ||
            static_cast<uint64_t>(target) >= codeEnd ||
            ((target - guestBaseAddress) % 4) != 0) {
            result.status = Status::InvalidAddress;
            result.failureAddress = instruction.guestAddress;
            return result;
        }

        const size_t targetIndex =
            (target - guestBaseAddress) / 4;

        blockStarts[targetIndex] = true;

        if (i + 1 < decodedInstructions.size()) {
            blockStarts[i + 1] = true;
        }
    }

    size_t currentIndex = 0;

    while (currentIndex < decodedInstructions.size()) {
        TranslationBlock block{};
        block.guestStartAddress =
            decodedInstructions[currentIndex].guestAddress;

        while (currentIndex < decodedInstructions.size()) {
            const GuestInstruction& instruction =
                decodedInstructions[currentIndex];

            if (!block.instructions.empty() &&
                blockStarts[currentIndex]) {
                break;
            }

            block.instructions.push_back(instruction);
            ++currentIndex;

            if (instruction.decoded.operation ==
                PPCCore::Operation::Branch) {
                block.endsWithBranch = true;
                break;
            }
        }

        if (!block.instructions.empty()) {
            result.translatedInstructions +=
                block.instructions.size();

            result.blocks.push_back(std::move(block));
        }
    }

    result.status = Status::Success;
    return result;
}

}
