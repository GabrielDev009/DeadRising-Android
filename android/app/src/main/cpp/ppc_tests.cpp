
#include "ppc_tests.h"
#include "ppc_core.h"

namespace PPCTests {

    std::string runTests() {
        PPCCore::State state{};

        int passed = 0;
        int failed = 0;

        auto check = [&](bool condition) {
            if (condition) {
                passed++;
            } else {
                failed++;
            }
        };

        using PPCCore::Instruction;
        using PPCCore::Operation;

        check(PPCCore::execute(
            state,
            Instruction{Operation::LoadImmediate, 1, 0, 0, 10}
        ));

        check(PPCCore::execute(
            state,
            Instruction{Operation::LoadImmediate, 2, 0, 0, 5}
        ));

        check(PPCCore::execute(
            state,
            Instruction{Operation::Add, 3, 1, 2, 0}
        ));

        check(state.registers[3] == 15);

        check(PPCCore::execute(
            state,
            Instruction{Operation::BitwiseXor, 4, 1, 2, 0}
        ));

        check(state.registers[4] == 15);

        check(!PPCCore::execute(
            state,
            Instruction{Operation::Add, 32, 1, 2, 0}
        ));

        return "PPC CORE TESTS\n"
               "Passed: " + std::to_string(passed) +
               "\nFailed: " + std::to_string(failed);
    }
}
