cmake_minimum_required(VERSION 3.22.1)

project(deadrising_native)

add_library(
    native-lib
    SHARED
    native-lib.cpp
    architecture.cpp
    ppc_core.cpp
    ppc_tests.cpp
    guest_memory.cpp
    ppc_decoder.cpp
    ppc_executor.cpp
    ppc_runtime.cpp
    static_recompiler.cpp
    static_recompiler_tests.cpp
    arm64_emitter.cpp
    arm64_emitter_tests.cpp
    block_translator.cpp
    block_translator_tests.cpp
)

find_library(log-lib log)

target_compile_features(native-lib PRIVATE cxx_std_17)

target_compile_options(native-lib PRIVATE
    -O2
    -Wall
    -Wextra
)

target_link_libraries(
    native-lib
    ${log-lib}
)
