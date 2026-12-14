
#include "arm64_emitter_tests.h"
#include "arm64_emitter.h"

#include <sstream>
#include <vector>

namespace ARM64EmitterTests {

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

        // Teste 1: ADDI positivo
        {
            PPCCore::Instruction instruction{
                PPCCore::Operation::AddImmediate,
                3, 2, 0, 5
            };

            std::vector<uint32_t> output;

            auto result = ARM64Emitter::emitAddImmediate(
                instruction, output
            );

            check(
                "ADDI positive immediate",
                result.status == ARM64Emitter::Status::Success &&
                result.emittedInstructions == 1 &&
                output.size() == 1 &&
                output[0] == 0x91001443u
            );
        }

        // Teste 2: ADDI negativo
        {
            PPCCore::Instruction instruction{
                PPCCore::Operation::AddImmediate,
                3, 2, 0,
                static_cast<uint32_t>(-5)
            };

            std::vector<uint32_t> output;

            auto result = ARM64Emitter::emitAddImmediate(
                instruction, output
            );

            check(
                "ADDI negative immediate",
                result.status == ARM64Emitter::Status::Success &&
                result.emittedInstructions == 1 &&
                output.size() == 1 &&
                output[0] == 0xD1001443u
            );
        }

        // Teste 3: registrador zero como origem
        {
            PPCCore::Instruction instruction{
                PPCCore::Operation::AddImmediate,
                3, 0, 0, 5
            };

            std::vector<uint32_t> output;

            auto result = ARM64Emitter::emitAddImmediate(
                instruction, output
            );

            check(
                "Zero source register",
                result.status == ARM64Emitter::Status::Success &&
                output.size() == 1 &&
                output[0] == 0x910017E3u
            );
        }

        // Teste 4: operação não suportada
        {
            PPCCore::Instruction instruction{
                PPCCore::Operation::Add,
                3, 2, 1, 0
            };

            std::vector<uint32_t> output;

            auto result = ARM64Emitter::emitAddImmediate(
                instruction, output
            );

            check(
                "Unsupported operation",
                result.status ==
                    ARM64Emitter::Status::UnsupportedOperation &&
                output.empty()
            );
        }

        // Teste 5: registrador inválido
        {
            PPCCore::Instruction instruction{
                PPCCore::Operation::AddImmediate,
                32, 2, 0, 5
            };

            std::vector<uint32_t> output;

            auto result = ARM64Emitter::emitAddImmediate(
                instruction, output
            );

            check(
                "Invalid destination register",
                result.status ==
                    ARM64Emitter::Status::InvalidRegister &&
                output.empty()
            );
        }

        // Teste 6: imediato fora do limite
        {
            PPCCore::Instruction instruction{
                PPCCore::Operation::AddImmediate,
                3, 2, 0, 5000
            };

            std::vector<uint32_t> output;

            auto result = ARM64Emitter::emitAddImmediate(
                instruction, output
            );

            check(
                "Immediate out of range",
                result.status ==
                    ARM64Emitter::Status::ImmediateOutOfRange &&
                output.empty()
            );
        }

        report << "\nARM64 EMITTER TESTS\n";
        report << "Passed: " << passed << "\n";
        report << "Failed: " << failed << "\n";
        report << "Total: " << (passed + failed) << "\n";

        return report.str();
    }

}
