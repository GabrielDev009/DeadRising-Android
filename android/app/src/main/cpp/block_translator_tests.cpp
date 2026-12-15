
#include "block_translator_tests.h"
#include "block_translator.h"

#include <sstream>
#include <vector>

namespace BlockTranslatorTests {

std::string runTests() {
    std::ostringstream report;
    int passed = 0;
    int failed = 0;

    auto check = [&](bool condition, const char* name) {
        if (condition) {
            ++passed;
            report << "[PASS] " << name << "\n";
        } else {
            ++failed;
            report << "[FAIL] " << name << "\n";
        }
    };

    auto makeAnalysis = []() {
        StaticRecompiler::AnalysisResult analysis{};
        analysis.status = StaticRecompiler::Status::Success;
        analysis.blocks.emplace_back();
        analysis.blocks[0].guestStartAddress = 0x1000;
        return analysis;
    };

    auto addInstruction = [](
        StaticRecompiler::AnalysisResult& analysis,
        size_t blockIndex,
        PPCCore::Operation operation,
        uint8_t destination,
        uint8_t sourceA,
        uint8_t sourceB,
        uint32_t immediate,
        uint32_t address
    ) {
        StaticRecompiler::GuestInstruction instruction{};
        instruction.guestAddress = address;

        instruction.decoded.operation = operation;
        instruction.decoded.destination = destination;
        instruction.decoded.sourceA = sourceA;
        instruction.decoded.sourceB = sourceB;
        instruction.decoded.immediate = immediate;

        analysis.blocks[blockIndex].instructions.push_back(instruction);
    };

    {
        auto analysis = makeAnalysis();
        addInstruction(
            analysis, 0, PPCCore::Operation::AddImmediate,
            1, 2, 0, 10, 0x1000
        );

        const auto result = BlockTranslator::translate(analysis);

        check(
            result.status == BlockTranslator::Status::Success &&
            result.translatedInstructions == 1 &&
            !result.arm64Code.empty(),
            "ADDI translation"
        );
    }

    {
        auto analysis = makeAnalysis();
        addInstruction(
            analysis, 0, PPCCore::Operation::Add,
            1, 2, 3, 0, 0x1000
        );

        const auto result = BlockTranslator::translate(analysis);

        check(
            result.status == BlockTranslator::Status::Success &&
            result.translatedInstructions == 1 &&
            result.arm64Code.size() == 4,
            "ADD translation"
        );
    }

    {
        auto analysis = makeAnalysis();
        addInstruction(
            analysis, 0, PPCCore::Operation::Subtract,
            1, 2, 3, 0, 0x1000
        );

        const auto result = BlockTranslator::translate(analysis);

        check(
            result.status == BlockTranslator::Status::Success &&
            result.translatedInstructions == 1 &&
            result.arm64Code.size() == 4,
            "SUB translation"
        );
    }

    {
        auto analysis = makeAnalysis();
        addInstruction(
            analysis, 0, PPCCore::Operation::BitwiseAnd,
            1, 2, 3, 0, 0x1000
        );

        const auto result = BlockTranslator::translate(analysis);

        check(
            result.status == BlockTranslator::Status::Success &&
            result.translatedInstructions == 1 &&
            result.arm64Code.size() == 4,
            "AND translation"
        );
    }

    {
        auto analysis = makeAnalysis();
        addInstruction(
            analysis, 0, PPCCore::Operation::LoadWord,
            1, 2, 0, 0, 0x1000
        );

        const auto result = BlockTranslator::translate(analysis);

        check(
            result.status == BlockTranslator::Status::UnsupportedOperation &&
            result.failedBlock == 0 &&
            result.failedInstruction == 0 &&
            result.failureGuestAddress == 0x1000,
            "Unsupported operation detection and address"
        );
    }

    {
        auto analysis = makeAnalysis();
        addInstruction(
            analysis, 0, PPCCore::Operation::Add,
            32, 2, 3, 0, 0x1000
        );

        const auto result = BlockTranslator::translate(analysis);

        check(
            result.status == BlockTranslator::Status::InvalidInstruction &&
            result.failedBlock == 0 &&
            result.failedInstruction == 0 &&
            result.failureGuestAddress == 0x1000,
            "Invalid register detection and address"
        );
    }

    {
        StaticRecompiler::AnalysisResult analysis{};
        analysis.status = StaticRecompiler::Status::Success;

        const auto result = BlockTranslator::translate(analysis);

        check(
            result.status == BlockTranslator::Status::EmptyInput,
            "Empty block list detection"
        );
    }

    {
        StaticRecompiler::AnalysisResult analysis{};
        analysis.status = StaticRecompiler::Status::UnsupportedInstruction;
        analysis.failureAddress = 0x1234;

        const auto result = BlockTranslator::translate(analysis);

        check(
            result.status ==
                BlockTranslator::Status::UnsupportedGuestInstruction &&
            result.failureGuestAddress == 0x1234,
            "Unsupported guest instruction reporting"
        );
    }

    {
        StaticRecompiler::AnalysisResult analysis{};
        analysis.status = StaticRecompiler::Status::InvalidAddress;
        analysis.failureAddress = 0x2340;

        const auto result = BlockTranslator::translate(analysis);

        check(
            result.status ==
                BlockTranslator::Status::InvalidAnalysisAddress &&
            result.failureGuestAddress == 0x2340,
            "Invalid analysis address reporting"
        );
    }

    {
        StaticRecompiler::AnalysisResult analysis{};
        analysis.status = StaticRecompiler::Status::InstructionLimitReached;

        const auto result = BlockTranslator::translate(analysis);

        check(
            result.status ==
                BlockTranslator::Status::InstructionLimitReached,
            "Instruction limit reporting"
        );
    }

    {
        StaticRecompiler::AnalysisResult analysis{};
        analysis.status = StaticRecompiler::Status::EmptyInput;

        const auto result = BlockTranslator::translate(analysis);

        check(
            result.status == BlockTranslator::Status::EmptyInput,
            "Empty analysis status preservation"
        );
    }

    {
        auto analysis = makeAnalysis();

        analysis.blocks.emplace_back();
        analysis.blocks[1].guestStartAddress = 0x2000;

        addInstruction(
            analysis, 0, PPCCore::Operation::AddImmediate,
            1, 2, 0, 10, 0x1000
        );

        addInstruction(
            analysis, 1, PPCCore::Operation::AddImmediate,
            3, 4, 0, 20, 0x2000
        );

        const auto result = BlockTranslator::translate(analysis);

        check(
            result.status == BlockTranslator::Status::Success &&
            result.blocks.size() == 2 &&
            result.translatedInstructions == 2,
            "Multiple block translation"
        );

        check(
            result.blocks.size() == 2 &&
            result.blocks[0].guestStartAddress == 0x1000 &&
            result.blocks[1].guestStartAddress == 0x2000,
            "Guest block address preservation"
        );

        check(
            result.blocks.size() == 2 &&
            result.blocks[0].arm64CodeOffset == 0 &&
            result.blocks[1].arm64CodeOffset ==
                result.blocks[0].arm64CodeSize,
            "ARM64 block offset tracking"
        );

        check(
            result.blocks.size() == 2 &&
            result.blocks[0].translatedInstructions == 1 &&
            result.blocks[1].translatedInstructions == 1 &&
            result.blocks[0].arm64CodeSize > 0 &&
            result.blocks[1].arm64CodeSize > 0,
            "Per-block translation metadata"
        );
    }

    {
        auto analysis = makeAnalysis();
        analysis.blocks.emplace_back();
        analysis.blocks[1].guestStartAddress = 0x2000;

        const auto result = BlockTranslator::translate(analysis);

        check(
            result.status == BlockTranslator::Status::EmptyInput &&
            result.failedBlock == 0,
            "Empty block detection"
        );
    }

    report << "\nRESULT: " << passed << " passed, "
           << failed << " failed";

    return report.str();
}

}
