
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

        // 1: ADDI positivo
        {
            PPCCore::Instruction i{
                PPCCore::Operation::AddImmediate, 3, 2, 0, 5
            };
            std::vector<uint32_t> out;
            auto r = ARM64Emitter::emitAddImmediate(i, out);

            check("ADDI positive",
                r.status == ARM64Emitter::Status::Success &&
                r.emittedInstructions == 3 && out.size() == 3 &&
                out[0] == 0xB9400B90u &&
                out[1] == 0x11001610u &&
                out[2] == 0xB9000F90u);
        }

        // 2: ADDI negativo
        {
            PPCCore::Instruction i{
                PPCCore::Operation::AddImmediate,
                3, 2, 0, static_cast<uint32_t>(-5)
            };
            std::vector<uint32_t> out;
            auto r = ARM64Emitter::emitAddImmediate(i, out);

            check("ADDI negative",
                r.status == ARM64Emitter::Status::Success &&
                r.emittedInstructions == 3 && out.size() == 3 &&
                out[0] == 0xB9400B90u &&
                out[1] == 0x51001610u &&
                out[2] == 0xB9000F90u);
        }

        // 3: ADDI com origem r0
        {
            PPCCore::Instruction i{
                PPCCore::Operation::AddImmediate, 3, 0, 0, 5
            };
            std::vector<uint32_t> out;
            auto r = ARM64Emitter::emitAddImmediate(i, out);

            check("PowerPC zero base register",
                r.status == ARM64Emitter::Status::Success &&
                r.emittedInstructions == 3 && out.size() == 3 &&
                out[0] == 0x2A1F03F0u &&
                out[1] == 0x11001610u &&
                out[2] == 0xB9000F90u);
        }

        // 4: ADDI não suportado
        {
            PPCCore::Instruction i{
                PPCCore::Operation::Subtract, 3, 2, 1, 0
            };
            std::vector<uint32_t> out;
            auto r = ARM64Emitter::emitAddImmediate(i, out);

            check("Unsupported ADDI operation",
                r.status == ARM64Emitter::Status::UnsupportedOperation &&
                out.empty());
        }

        // 5: destino ADDI inválido
        {
            PPCCore::Instruction i{
                PPCCore::Operation::AddImmediate, 32, 2, 0, 5
            };
            std::vector<uint32_t> out;
            auto r = ARM64Emitter::emitAddImmediate(i, out);

            check("Invalid ADDI destination",
                r.status == ARM64Emitter::Status::InvalidRegister &&
                out.empty());
        }

        // 6: imediato fora do limite
        {
            PPCCore::Instruction i{
                PPCCore::Operation::AddImmediate, 3, 2, 0, 5000
            };
            std::vector<uint32_t> out;
            auto r = ARM64Emitter::emitAddImmediate(i, out);

            check("Immediate out of range",
                r.status == ARM64Emitter::Status::ImmediateOutOfRange &&
                out.empty());
        }

        // 7: ADD
        {
            PPCCore::Instruction i{
                PPCCore::Operation::Add, 3, 2, 1, 0
            };
            std::vector<uint32_t> out;
            auto r = ARM64Emitter::emitAdd(i, out);

            check("ADD register operation",
                r.status == ARM64Emitter::Status::Success &&
                r.emittedInstructions == 4 && out.size() == 4 &&
                out[0] == 0xB9400B90u &&
                out[1] == 0xB9400791u &&
                out[2] == 0x0B110210u &&
                out[3] == 0xB9000F90u);
        }

        // 8: ADD com origem inválida
        {
            PPCCore::Instruction i{
                PPCCore::Operation::Add, 3, 2, 32, 0
            };
            std::vector<uint32_t> out;
            auto r = ARM64Emitter::emitAdd(i, out);

            check("ADD invalid source register",
                r.status == ARM64Emitter::Status::InvalidRegister &&
                out.empty());
        }

        // 9: SUB
        {
            PPCCore::Instruction i{
                PPCCore::Operation::Subtract, 3, 2, 1, 0
            };
            std::vector<uint32_t> out;
            auto r = ARM64Emitter::emitSubtract(i, out);

            check("SUB register operation",
                r.status == ARM64Emitter::Status::Success &&
                r.emittedInstructions == 4 && out.size() == 4 &&
                out[0] == 0xB9400B90u &&
                out[1] == 0xB9400791u &&
                out[2] == 0x4B110210u &&
                out[3] == 0xB9000F90u);
        }

        // 10: SUB com origem inválida
        {
            PPCCore::Instruction i{
                PPCCore::Operation::Subtract, 3, 2, 32, 0
            };
            std::vector<uint32_t> out;
            auto r = ARM64Emitter::emitSubtract(i, out);

            check("SUB invalid source register",
                r.status == ARM64Emitter::Status::InvalidRegister &&
                out.empty());
        }

        // 11: AND
        {
            PPCCore::Instruction i{
                PPCCore::Operation::BitwiseAnd, 3, 2, 1, 0
            };
            std::vector<uint32_t> out;
            auto r = ARM64Emitter::emitBitwiseAnd(i, out);

            check("AND register operation",
                r.status == ARM64Emitter::Status::Success &&
                r.emittedInstructions == 4 && out.size() == 4 &&
                out[0] == 0xB9400B90u &&
                out[1] == 0xB9400791u &&
                out[2] == 0x0A110210u &&
                out[3] == 0xB9000F90u);
        }

        // 12: AND com registrador inválido
        {
            PPCCore::Instruction i{
                PPCCore::Operation::BitwiseAnd, 3, 2, 32, 0
            };
            std::vector<uint32_t> out;
            auto r = ARM64Emitter::emitBitwiseAnd(i, out);

            check("AND invalid source register",
                r.status == ARM64Emitter::Status::InvalidRegister &&
                out.empty());
        }

        report << "\nARM64 EMITTER TESTS\n";
        report << "Passed: " << passed << "\n";
        report << "Failed: " << failed << "\n";
        report << "Total: " << (passed + failed) << "\n";

        return report.str();
    }

}
