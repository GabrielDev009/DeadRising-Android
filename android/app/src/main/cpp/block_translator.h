
#pragma once

#include <cstdint>
#include <cstddef>
#include <vector>

#include "static_recompiler.h"

namespace BlockTranslator {

    enum class Status {
        Success,
        EmptyInput,
        UnsupportedOperation,
        InvalidInstruction
    };

    struct TranslationResult {
        Status status = Status::EmptyInput;

        std::vector<uint32_t> arm64Code;

        size_t translatedInstructions = 0;

        size_t failedBlock = 0;

        size_t failedInstruction = 0;
    };

    TranslationResult translate(
        const StaticRecompiler::AnalysisResult& analysis
    );

}
