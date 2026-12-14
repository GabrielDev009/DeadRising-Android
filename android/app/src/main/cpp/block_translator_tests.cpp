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
            result.failedInstruction == 0,
            "Unsupported operation detection"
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
            result.failedInstruction == 0,
            "Invalid register detection"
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

    report << "\nRESULT: " << passed << " passed, "
           << failed << " failed";

    return report.str();
}

}
