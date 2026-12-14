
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
        return analysis;
    };

    auto addInstruction = [](
        StaticRecompiler::AnalysisResult& analysis,
        PPCCore::Operation operation,
        uint8_t destination,
        uint8_t sourceA,
        uint8_t sourceB,
        uint32_t immediate
    ) {
        StaticRecompiler::GuestInstruction instruction{};
        instruction.guestAddress =
            0x1000 + static_cast<uint32_t>(
                analysis.blocks[0].instructions.size() * 4
            );

        instruction.decoded.operation = operation;
        instruction.decoded.destination = destination;
        instruction.decoded.sourceA = sourceA;
        instruction.decoded.sourceB = sourceB;
        instruction.decoded.immediate = immediate;

        analysis.blocks[0].instructions.push_back(instruction);
    };

    {
        auto analysis = makeAnalysis();
        addInstruction(
            analysis, PPCCore::Operation::AddImmediate,
            1, 2, 0, 10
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
            analysis, PPCCore::Operation::Add,
            1, 2, 3, 0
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
            analysis, PPCCore::Operation::Subtract,
            1, 2, 3, 0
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
            analysis, PPCCore::Operation::BitwiseAnd,
            1, 2, 3, 0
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
            analysis, PPCCore::Operation::LoadWord,
            1, 2, 0, 0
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
            analysis, PPCCore::Operation::Add,
            32, 2, 3, 0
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
            "Empty block detection"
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

    report << "\nRESULT: " << passed << " passed, "
           << failed << " failed";

    return report.str();
}

}
