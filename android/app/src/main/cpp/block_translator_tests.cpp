
    {
        auto analysis = makeAnalysis();

        analysis.blocks[0].endsWithBranch = true;
        analysis.blocks.emplace_back();
        analysis.blocks[1].guestStartAddress = 0x2000;

        StaticRecompiler::GuestInstruction branch{};
        branch.guestAddress = 0x1000;
        branch.decoded.operation = PPCCore::Operation::Branch;
        branch.decoded.immediate = 0x1000;
        branch.decoded.absoluteAddress = false;
        branch.decoded.link = false;

        analysis.blocks[0].instructions.push_back(branch);

        addInstruction(
            analysis, 1, PPCCore::Operation::AddImmediate,
            1, 2, 0, 10, 0x2000
        );

        const auto result = BlockTranslator::translate(analysis);

        check(
            result.status == BlockTranslator::Status::Success &&
            result.blocks.size() == 2 &&
            result.blocks[0].hasBranch &&
            result.blocks[0].branchTargetGuestAddress == 0x2000 &&
            result.blocks[0].branchTargetBlockIndex == 1,
            "Relative branch target mapping"
        );
    }

    {
        auto analysis = makeAnalysis();

        analysis.blocks[0].endsWithBranch = true;
        analysis.blocks.emplace_back();
        analysis.blocks[1].guestStartAddress = 0x2000;

        StaticRecompiler::GuestInstruction branch{};
        branch.guestAddress = 0x1000;
        branch.decoded.operation = PPCCore::Operation::Branch;
        branch.decoded.immediate = 0x2000;
        branch.decoded.absoluteAddress = true;
        branch.decoded.link = true;

        analysis.blocks[0].instructions.push_back(branch);

        addInstruction(
            analysis, 1, PPCCore::Operation::AddImmediate,
            1, 2, 0, 10, 0x2000
        );

        const auto result = BlockTranslator::translate(analysis);

        check(
            result.status == BlockTranslator::Status::Success &&
            result.blocks[0].branchUsesLinkRegister,
            "Branch link flag preservation"
        );
    }

    {
        auto analysis = makeAnalysis();

        analysis.blocks[0].endsWithBranch = true;

        StaticRecompiler::GuestInstruction branch{};
        branch.guestAddress = 0x1000;
        branch.decoded.operation = PPCCore::Operation::Branch;
        branch.decoded.immediate = 0x2000;
        branch.decoded.absoluteAddress = true;

        analysis.blocks[0].instructions.push_back(branch);

        const auto result = BlockTranslator::translate(analysis);

        check(
            result.status ==
                BlockTranslator::Status::InvalidAnalysisAddress &&
            result.failureGuestAddress == 0x2000,
            "Missing branch target detection"
        );
    }

    {
        auto analysis = makeAnalysis();

        StaticRecompiler::GuestInstruction branch{};
        branch.guestAddress = 0x1000;
        branch.decoded.operation = PPCCore::Operation::Branch;
        branch.decoded.immediate = 0x1000;

        analysis.blocks[0].instructions.push_back(branch);

        const auto result = BlockTranslator::translate(analysis);

        check(
            result.status == BlockTranslator::Status::InvalidInstruction,
            "Branch block consistency validation"
        );
    }
