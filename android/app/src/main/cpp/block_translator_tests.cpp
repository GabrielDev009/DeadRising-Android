
#include "block_translator_tests.h"
#include "block_translator.h"

#include <sstream>
#include <vector>
#include <cstdint>

namespace BlockTranslatorTests {

namespace {

StaticRecompiler::AnalysisResult makeAnalysis() {
    StaticRecompiler::AnalysisResult analysis{};
    analysis.status = StaticRecompiler::Status::Success;

    StaticRecompiler::TranslationBlock block{};
    block.guestStartAddress = 0x1000;

    analysis.blocks.push_back(block);
    return analysis;
}

void addInstruction(
    StaticRecompiler::AnalysisResult& analysis,
    size_t blockIndex,
    PPCCore::Operation operation,
    uint8_t destination,
    uint8_t sourceA,
    uint8_t sourceB,
    uint32_t immediate,
    uint32_t address
) {
    StaticRecompiler::GuestInstruction guest{};
    guest.guestAddress = address;
    guest.decoded.operation = operation;
    guest.decoded.destination = destination;
    guest.decoded.sourceA = sourceA;
    guest.decoded.sourceB = sourceB;
    guest.decoded.immediate = immediate;

    analysis.blocks[blockIndex].instructions.push_back(guest);
}

}

std::string runTests() {
    std::ostringstream report;
    int passed = 0;
    int failed = 0;

    auto check = [&](const char* name, bool condition) {
        if (condition) {
            ++passed;
            report << "[PASS] " << name << "\n";
        } else {
            ++failed;
            report << "[FAIL] " << name << "\n";
        }
    };

    // 1
    {
        auto analysis = makeAnalysis();
        addInstruction(analysis, 0,
            PPCCore::Operation::AddImmediate,
            3, 2, 0, 5, 0x1000);

        auto result = BlockTranslator::translate(analysis);

        check("ADDI translation",
            result.status == BlockTranslator::Status::Success &&
            result.translatedInstructions == 1 &&
            !result.arm64Code.empty());
    }

    // 2
    {
        auto analysis = makeAnalysis();
        addInstruction(analysis, 0,
            PPCCore::Operation::Add,
            3, 2, 1, 0, 0x1000);

        auto result = BlockTranslator::translate(analysis);

        check("ADD translation",
            result.status == BlockTranslator::Status::Success &&
            result.arm64Code.size() == 4);
    }

    // 3
    {
        auto analysis = makeAnalysis();
        addInstruction(analysis, 0,
            PPCCore::Operation::Subtract,
            3, 2, 1, 0, 0x1000);

        auto result = BlockTranslator::translate(analysis);

        check("SUB translation",
            result.status == BlockTranslator::Status::Success &&
            result.arm64Code.size() == 4);
    }

    // 4
    {
        auto analysis = makeAnalysis();
        addInstruction(analysis, 0,
            PPCCore::Operation::BitwiseAnd,
            3, 2, 1, 0, 0x1000);

        auto result = BlockTranslator::translate(analysis);

        check("AND translation",
            result.status == BlockTranslator::Status::Success &&
            result.arm64Code.size() == 4);
    }

    // 5
    {
        auto analysis = makeAnalysis();
        addInstruction(analysis, 0,
            PPCCore::Operation::BitwiseOr,
            3, 2, 1, 0, 0x1000);

        auto result = BlockTranslator::translate(analysis);

        check("Unsupported operation",
            result.status ==
                BlockTranslator::Status::UnsupportedOperation);
    }

    // 6
    {
        auto analysis = makeAnalysis();
        addInstruction(analysis, 0,
            PPCCore::Operation::Add,
            32, 2, 1, 0, 0x1000);

        auto result = BlockTranslator::translate(analysis);

        check("Invalid destination register",
            result.status == BlockTranslator::Status::InvalidInstruction);
    }

    // 7
    {
        auto analysis = makeAnalysis();
        addInstruction(analysis, 0,
            PPCCore::Operation::Add,
            3, 2, 32, 0, 0x1000);

        auto result = BlockTranslator::translate(analysis);

        check("Invalid source register",
            result.status == BlockTranslator::Status::InvalidInstruction);
    }

    // 8
    {
        auto analysis = makeAnalysis();
        analysis.blocks.clear();

        auto result = BlockTranslator::translate(analysis);

        check("Empty block list",
            result.status == BlockTranslator::Status::EmptyInput);
    }

    // 9
    {
        auto analysis = makeAnalysis();

        auto result = BlockTranslator::translate(analysis);

        check("Empty translation block",
            result.status == BlockTranslator::Status::EmptyInput);
    }

    // 10
    {
        auto analysis = makeAnalysis();
        analysis.status = StaticRecompiler::Status::EmptyInput;

        auto result = BlockTranslator::translate(analysis);

        check("Empty input status mapping",
            result.status == BlockTranslator::Status::EmptyInput);
    }

    // 11
    {
        auto analysis = makeAnalysis();
        analysis.status =
            StaticRecompiler::Status::UnsupportedInstruction;
        analysis.failureAddress = 0x1234;

        auto result = BlockTranslator::translate(analysis);

        check("Unsupported instruction status mapping",
            result.status ==
                BlockTranslator::Status::UnsupportedGuestInstruction &&
            result.failureGuestAddress == 0x1234);
    }

    // 12
    {
        auto analysis = makeAnalysis();
        analysis.status = StaticRecompiler::Status::InvalidAddress;
        analysis.failureAddress = 0x2000;

        auto result = BlockTranslator::translate(analysis);

        check("Invalid address status mapping",
            result.status ==
                BlockTranslator::Status::InvalidAnalysisAddress &&
            result.failureGuestAddress == 0x2000);
    }

    // 13
    {
        auto analysis = makeAnalysis();
        analysis.status =
            StaticRecompiler::Status::InstructionLimitReached;

        auto result = BlockTranslator::translate(analysis);

        check("Instruction limit status mapping",
            result.status ==
                BlockTranslator::Status::InstructionLimitReached);
    }

    // 14
    {
        auto analysis = makeAnalysis();
        addInstruction(analysis, 0,
            PPCCore::Operation::AddImmediate,
            3, 2, 0, 5, 0x1000);

        auto result = BlockTranslator::translate(analysis);

        check("Block metadata",
            result.status == BlockTranslator::Status::Success &&
            result.blocks.size() == 1 &&
            result.blocks[0].guestStartAddress == 0x1000 &&
            result.blocks[0].arm64CodeOffset == 0 &&
            result.blocks[0].arm64CodeSize == 3);
    }

    // 15
    {
        auto analysis = makeAnalysis();

        addInstruction(analysis, 0,
            PPCCore::Operation::AddImmediate,
            3, 2, 0, 5, 0x1000);

        StaticRecompiler::TranslationBlock second{};
        second.guestStartAddress = 0x2000;
        analysis.blocks.push_back(second);

        addInstruction(analysis, 1,
            PPCCore::Operation::AddImmediate,
            4, 2, 0, 10, 0x2000);

        auto result = BlockTranslator::translate(analysis);

        check("Multiple block metadata",
            result.status == BlockTranslator::Status::Success &&
            result.blocks.size() == 2 &&
            result.blocks[1].arm64CodeOffset == 3 &&
            result.blocks[1].arm64CodeSize == 3);
    }

    // 16
    {
        auto analysis = makeAnalysis();
        addInstruction(analysis, 0,
            PPCCore::Operation::BitwiseOr,
            3, 2, 1, 0, 0x1000);

        auto result = BlockTranslator::translate(analysis);

        check("Failure location reporting",
            result.status ==
                BlockTranslator::Status::UnsupportedOperation &&
            result.failedBlock == 0 &&
            result.failedInstruction == 0 &&
            result.failureGuestAddress == 0x1000);
    }

    // 17: desvio relativo
    {
        auto analysis = makeAnalysis();

        analysis.blocks[0].endsWithBranch = true;

        StaticRecompiler::TranslationBlock second{};
        second.guestStartAddress = 0x2000;
        analysis.blocks.push_back(second);

        StaticRecompiler::GuestInstruction branch{};
        branch.guestAddress = 0x1000;
        branch.decoded.operation = PPCCore::Operation::Branch;
        branch.decoded.immediate = 0x1000;
        branch.decoded.absoluteAddress = false;
        branch.decoded.link = false;

        analysis.blocks[0].instructions.push_back(branch);

        addInstruction(analysis, 1,
            PPCCore::Operation::AddImmediate,
            1, 2, 0, 10, 0x2000);

        auto result = BlockTranslator::translate(analysis);

        check("Relative branch target mapping",
            result.status == BlockTranslator::Status::Success &&
            result.blocks.size() == 2 &&
            result.blocks[0].hasBranch &&
            result.blocks[0].branchTargetGuestAddress == 0x2000 &&
            result.blocks[0].branchTargetBlockIndex == 1);
    }

    // 18: preservação do link
    {
        auto analysis = makeAnalysis();

        analysis.blocks[0].endsWithBranch = true;

        StaticRecompiler::TranslationBlock second{};
        second.guestStartAddress = 0x2000;
        analysis.blocks.push_back(second);

        StaticRecompiler::GuestInstruction branch{};
        branch.guestAddress = 0x1000;
        branch.decoded.operation = PPCCore::Operation::Branch;
        branch.decoded.immediate = 0x2000;
        branch.decoded.absoluteAddress = true;
        branch.decoded.link = true;

        analysis.blocks[0].instructions.push_back(branch);

        addInstruction(analysis, 1,
            PPCCore::Operation::AddImmediate,
            1, 2, 0, 10, 0x2000);

        auto result = BlockTranslator::translate(analysis);

        check("Branch link flag preservation",
            result.status == BlockTranslator::Status::Success &&
            result.blocks[0].branchUsesLinkRegister);
    }

    // 19: destino inexistente
    {
        auto analysis = makeAnalysis();

        analysis.blocks[0].endsWithBranch = true;

        StaticRecompiler::GuestInstruction branch{};
        branch.guestAddress = 0x1000;
        branch.decoded.operation = PPCCore::Operation::Branch;
        branch.decoded.immediate = 0x2000;
        branch.decoded.absoluteAddress = true;

        analysis.blocks[0].instructions.push_back(branch);

        auto result = BlockTranslator::translate(analysis);

        check("Missing branch target detection",
            result.status ==
                BlockTranslator::Status::InvalidAnalysisAddress &&
            result.failureGuestAddress == 0x2000);
    }

    // 20: consistência do bloco
    {
        auto analysis = makeAnalysis();

        StaticRecompiler::GuestInstruction branch{};
        branch.guestAddress = 0x1000;
        branch.decoded.operation = PPCCore::Operation::Branch;
        branch.decoded.immediate = 0x1000;

        analysis.blocks[0].instructions.push_back(branch);

        auto result = BlockTranslator::translate(analysis);

        check("Branch block consistency validation",
            result.status == BlockTranslator::Status::InvalidInstruction);
    }

    report << "\nBLOCK TRANSLATOR TESTS\n";
    report << "Passed: " << passed << "\n";
    report << "Failed: " << failed << "\n";
    report << "Total: " << (passed + failed) << "\n";

    return report.str();
}

}
