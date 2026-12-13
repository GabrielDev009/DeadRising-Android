
#include "ppc_tests.h"
#include "ppc_core.h"
#include "ppc_decoder.h"
#include "ppc_executor.h"
#include "ppc_runtime.h"
#include "guest_memory.h"

#include <vector>
#include <string>

namespace PPCTests {

    std::string runTests() {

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

        // 1. CORE TESTS

        PPCCore::State state{};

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

        // 2. MEMORY TESTS

        GuestMemory memory(1024);

        check(memory.write32(100, 0x12345678));

        uint32_t memoryValue = 0;

        check(memory.read32(100, memoryValue));
        check(memoryValue == 0x12345678);

        check(!memory.read32(1022, memoryValue));
        check(!memory.write32(1022, 0x12345678));

        // 3. DECODER TESTS

        PPCCore::Instruction decoded{};

        check(PPCDecoder::decode(0x3860000A, decoded));
        check(decoded.operation == Operation::AddImmediate);
        check(decoded.destination == 3);
        check(decoded.sourceA == 0);
        check(decoded.immediate == 10);

        // 4. EXECUTOR TESTS

        PPCCore::State executorState{};

        check(PPCExecutor::executeInstruction(
            executorState, 0x3860000A
        ));

        check(executorState.registers[3] == 10);

        check(PPCExecutor::executeInstruction(
            executorState, 0x38800005
        ));

        check(executorState.registers[4] == 5);

        check(PPCExecutor::executeInstruction(
            executorState, 0x7CA32214
        ));

        check(executorState.registers[5] == 15);

        check(!PPCExecutor::executeInstruction(
            executorState, 0x00000000
        ));

        // 5. BASIC RUNTIME TESTS

        PPCRuntime::RuntimeState runtime{};

        std::vector<uint32_t> program = {
            0x3860000A,
            0x38800005,
            0x7CA32214
        };

        auto result = PPCRuntime::run(
            runtime,
            program,
            100
        );

        check(result.status == PPCRuntime::RunStatus::Completed);
        check(result.executed == 3);
        check(runtime.pc == 12);
        check(runtime.cpu.registers[5] == 15);

        // 6. INSTRUCTION LIMIT TEST

        PPCRuntime::RuntimeState limitedRuntime{};

        auto limitedResult = PPCRuntime::run(
            limitedRuntime,
            program,
            2
        );

        check(
            limitedResult.status ==
            PPCRuntime::RunStatus::InstructionLimitReached
        );

        // 7. INVALID INSTRUCTION TEST

        PPCRuntime::RuntimeState invalidRuntime{};

        std::vector<uint32_t> invalidProgram = {
            0x00000000
        };

        auto invalidResult = PPCRuntime::run(
            invalidRuntime,
            invalidProgram,
            100
        );

        check(
            invalidResult.status ==
            PPCRuntime::RunStatus::InvalidInstruction
        );

        // 8. FORWARD BRANCH TEST

        PPCRuntime::RuntimeState branchRuntime{};

        std::vector<uint32_t> branchProgram = {
            0x48000008,
            0x38600063,
            0x38600007
        };

        auto branchResult = PPCRuntime::run(
            branchRuntime,
            branchProgram,
            100
        );

        check(branchResult.status ==
              PPCRuntime::RunStatus::Completed);

        check(branchResult.executed == 2);
        check(branchRuntime.pc == 12);
        check(branchRuntime.cpu.registers[3] == 7);

        // 9. LINK REGISTER TEST

        PPCRuntime::RuntimeState linkRuntime{};

        std::vector<uint32_t> linkProgram = {
            0x48000009,
            0x38600063,
            0x38600007
        };

        auto linkResult = PPCRuntime::run(
            linkRuntime,
            linkProgram,
            100
        );

        check(linkResult.status ==
              PPCRuntime::RunStatus::Completed);

        check(linkRuntime.cpu.linkRegister == 4);
        check(linkRuntime.cpu.registers[3] == 7);

        // 10. BACKWARD BRANCH TEST

        PPCRuntime::RuntimeState loopRuntime{};

        std::vector<uint32_t> loopProgram = {
            0x38600001,
            0x4BFFFFFC
        };

        auto loopResult = PPCRuntime::run(
            loopRuntime,
            loopProgram,
            4
        );

        check(loopResult.status ==
              PPCRuntime::RunStatus::InstructionLimitReached);

        check(loopResult.executed == 4);
        check(loopRuntime.pc == 0);

        // 11. INVALID BRANCH TEST

        PPCRuntime::RuntimeState badBranchRuntime{};

        std::vector<uint32_t> badBranchProgram = {
            0x4BFFFFFC
        };

        auto badBranchResult = PPCRuntime::run(
            badBranchRuntime,
            badBranchProgram,
            100
        );

        check(badBranchResult.status ==
              PPCRuntime::RunStatus::InvalidBranchTarget);

        check(badBranchResult.executed == 0);

        // FINAL REPORT

        return "PPC CORE TESTS\n"
               "Passed: " + std::to_string(passed) +
               "\nFailed: " + std::to_string(failed);
    }

}
