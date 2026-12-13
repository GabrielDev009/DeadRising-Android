
#include "ppc_runtime.h"
#include "ppc_executor.h"
#include "ppc_decoder.h"
#include "ppc_executor.h"
#include "ppc_runtime.h"
#include "guest_memory.h"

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

        // Core tests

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

        // Memory tests

        GuestMemory memory(1024);

        check(memory.write32(100, 0x12345678));

        uint32_t memoryValue = 0;

        check(memory.read32(100, memoryValue));
        check(memoryValue == 0x12345678);

        check(!memory.read32(1022, memoryValue));
        check(!memory.write32(1022, 0x12345678));

        // Decoder tests

        PPCCore::Instruction decoded{};

        check(PPCDecoder::decode(0x3860000A, decoded));
        check(decoded.operation == Operation::AddImmediate);
        check(decoded.destination == 3);
        check(decoded.sourceA == 0);
        check(decoded.immediate == 10);

        // Executor tests

        check(PPCExecutor::executeInstruction(
            state, 0x3860000A
        ));

        check(state.registers[3] == 10);

        check(PPCExecutor::executeInstruction(
            state, 0x38800005
        ));

        check(state.registers[4] == 5);

        check(PPCExecutor::executeInstruction(
            state, 0x7CA32214
        ));

        check(state.registers[5] == 15);

        check(!PPCExecutor::executeInstruction(
            state, 0x00000000
        ));

        // Runtime tests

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

        return "PPC CORE TESTS\n"
               "Passed: " + std::to_string(passed) +
               "\nFailed: " + std::to_string(failed);
    }
}
