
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
                PPCCore::Operation::AddImmediate, 3, 2, 0, 5
            };
            std::vector<uint32_t> output;
            auto result = ARM64Emitter::emitAddImmediate(instruction, output);

            check("ADDI positive",
                result.status == ARM64Emitter::Status::Success &&
                result.emittedInstructions == 3 &&
                output.size() == 3 &&
                output[0] == 0xB9400B90u &&
                output[1] == 0x11001610u &&
                output[2] == 0xB9000F90u
            );
        }

        // Teste 2: ADDI negativo
        {
            PPCCore::Instruction instruction{
                PPCCore::Operation::AddImmediate,
                3, 2, 0, static_cast<uint32_t>(-5)
            };
            std::vector<uint32_t> output;
            auto result = ARM64Emitter::emitAddImmediate(instruction, output);

            check("ADDI negative",
                result.status == ARM64Emitter::Status::Success &&
                result.emittedInstructions == 3 &&
                output.size() == 3 &&
                output[0] == 0xB9400B90u &&
                output[1] == 0x51001610u &&
                output[2] == 0xB9000F90u
            );
        }

        // Teste 3: origem PowerPC r0
        {
            PPCCore::Instruction instruction{
                PPCCore::Operation::AddImmediate, 3, 0, 0, 5
            };
            std::vector<uint32_t> output;
            auto result = ARM64Emitter::emitAddImmediate(instruction, output);

            check("PowerPC zero base register",
                result.status == ARM64Emitter::Status::Success &&
                result.emittedInstructions == 3 &&
                output.size() == 3 &&
                output[0] == 0x2A1F03F0u &&
                output[1] == 0x11001610u &&
                output[2] == 0xB9000F90u
            );
        }

        // Teste 4: operação não suportada
        {
            PPCCore::Instruction instruction{
                PPCCore::Operation::Subtract, 3, 2, 1, 0
            };
            std::vector<uint32_t> output;
            auto result = ARM64Emitter::emitAddImmediate(instruction, output);

            check("Unsupported ADDI operation",
                result.status == ARM64Emitter::Status::UnsupportedOperation &&
                output.empty()
            );
        }

        // Teste 5: destino inválido no ADDI
        {
            PPCCore::Instruction instruction{
                PPCCore::Operation::AddImmediate, 32, 2, 0, 5
            };
            std::vector<uint32_t> output;
            auto result = ARM64Emitter::emitAddImmediate(instruction, output);

            check("Invalid ADDI destination",
                result.status == ARM64Emitter::Status::InvalidRegister &&
                output.empty()
            );
        }

        // Teste 6: imediato fora do limite
        {
            PPCCore::Instruction instruction{
                PPCCore::Operation::AddImmediate, 3, 2, 0, 5000
            };
            std::vector<uint32_t> output;
            auto result = ARM64Emitter::emitAddImmediate(instruction, output);

            check("Immediate out of range",
                result.status == ARM64Emitter::Status::ImmediateOutOfRange &&
                output.empty()
            );
        }

        // Teste 7: ADD
        {
            PPCCore::Instruction instruction{
                PPCCore::Operation::Add, 3, 2, 1, 0
            };
            std::vector<uint32_t> output;
            auto result = ARM64Emitter::emitAdd(instruction, output);

            check("ADD register operation",
                result.status == ARM64Emitter::Status::Success &&
                result.emittedInstructions == 4 &&
                output.size() == 4 &&
                output[0] == 0xB9400B90u &&
                output[1] == 0xB9400791u &&
                output[2] == 0x0B110210u &&
                output[3] == 0xB9000F90u
            );
        }

        // Teste 8: origem inválida no ADD
        {
            PPCCore::Instruction instruction{
                PPCCore::Operation::Add, 3, 2, 32, 0
            };
            std::vector<uint32_t> output;
            auto result = ARM64Emitter::emitAdd(instruction, output);

            check("ADD invalid source register",
                result.status == ARM64Emitter::Status::InvalidRegister &&
                output.empty()
            );
        }

        // Teste 9: SUB
        {
            PPCCore::Instruction instruction{
                PPCCore::Operation::Subtract, 3, 2, 1, 0
            };
            std::vector<uint32_t> output;
            auto result = ARM64Emitter::emitSubtract(instruction, output);

            check("SUB register operation",
                result.status == ARM64Emitter::Status::Success &&
                result.emittedInstructions == 4 &&
                output.size() == 4 &&
                output[0] == 0xB9400B90u &&
                output[1] == 0xB9400791u &&
                output[2] == 0x4B110210u &&
                output[3] == 0xB9000F90u
            );
        }

        // Teste 10: registrador inválido no SUB
        {
            PPCCore::Instruction instruction{
                PPCCore::Operation::Subtract, 3, 2, 32, 0
            };
            std::vector<uint32_t> output;
            auto result = ARM64Emitter::emitSubtract(instruction, output);

            check("SUB invalid source register",
                result.status == ARM64Emitter::Status::InvalidRegister &&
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
