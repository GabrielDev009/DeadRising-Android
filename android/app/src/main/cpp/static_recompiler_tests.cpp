
#include "static_recompiler_tests.h"
#include "static_recompiler.h"

#include <sstream>
#include <vector>

namespace StaticRecompilerTests {

    std::string runTests() {
        std::ostringstream report;

        int passed = 0;
        int failed = 0;

        auto check = [&](const char* name, bool result) {
            if (result) {
                ++passed;
                report << "[PASS] " << name << "\n";
            } else {
                ++failed;
                report << "[FAIL] " << name << "\n";
            }
        };

        // Teste 1: entrada vazia
        {
            std::vector<uint32_t> code;

            auto result = StaticRecompiler::analyze(
                code, 0x1000, 100
            );

            check(
                "Empty input",
                result.status ==
                    StaticRecompiler::Status::EmptyInput
            );
        }

        // Teste 2: instrução não suportada
        {
            std::vector<uint32_t> code = {0};

            auto result = StaticRecompiler::analyze(
                code, 0x1000, 100
            );

            check(
                "Unsupported instruction",
                result.status ==
                    StaticRecompiler::Status::UnsupportedInstruction
            );
        }

        // Teste 3: limite de instruções
        {
            std::vector<uint32_t> code = {
                (14u << 26) | (3u << 21) | 5u,
                (14u << 26) | (4u << 21) | 10u
            };

            auto result = StaticRecompiler::analyze(
                code, 0x1000, 1
            );

            check(
                "Instruction limit",
                result.status ==
                    StaticRecompiler::Status::InstructionLimitReached
            );
        }

        // Teste 4: instrução ADDI válida
        {
            std::vector<uint32_t> code = {
                (14u << 26) |
                (3u << 21) |
                (0u << 16) |
                5u
            };

            auto result = StaticRecompiler::analyze(
                code, 0x1000, 100
            );

            check(
                "Valid ADDI translation analysis",
                result.status ==
                    StaticRecompiler::Status::Success &&
                result.translatedInstructions == 1 &&
                result.blocks.size() == 1
            );
        }

        // Teste 5: divisão de blocos por desvio
        {
            std::vector<uint32_t> code = {
                (18u << 26) | 8u,
                (14u << 26) | (3u << 21) | 1u,
                (14u << 26) | (4u << 21) | 2u
            };

            auto result = StaticRecompiler::analyze(
                code, 0x1000, 100
            );

            check(
                "Branch block separation",
                result.status ==
                    StaticRecompiler::Status::Success &&
                result.translatedInstructions == 3 &&
                result.blocks.size() == 3
            );
        }

        // Teste 6: destino de desvio fora do código
        {
            std::vector<uint32_t> code = {
                (18u << 26) | 0x1000u
            };

            auto result = StaticRecompiler::analyze(
                code, 0x1000, 100
            );

            check(
                "Invalid branch target",
                result.status ==
                    StaticRecompiler::Status::InvalidAddress
            );
        }

        report << "\n";
        report << "STATIC RECOMPILER TESTS\n";
        report << "Passed: " << passed << "\n";
        report << "Failed: " << failed << "\n";
        report << "Total: " << (passed + failed) << "\n";

        return report.str();
    }

}
