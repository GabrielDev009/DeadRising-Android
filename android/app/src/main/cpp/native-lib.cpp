#include <jni.h>
#include <string>

#include "architecture.h"
#include "ppc_tests.h"
#include "static_recompiler_tests.h"
#include "arm64_emitter_tests.h"
#include "block_translator_tests.h"

extern "C"
JNIEXPORT jstring JNICALL
Java_com_gabrieldead_risingandroid_MainActivity_getNativeStatus(
    JNIEnv* env,
    jobject /* this */
) {
    std::string status;

    status += "DEAD RISING ANDROID\n";
    status += "NATIVE C++ ENGINE\n\n";

    status += "HOST CPU: ";
    status += Architecture::getHostCPUName();
    status += "\n";

    status += "GUEST CPU: ";
    status += Architecture::getGuestCPUName();
    status += "\n\n";

    status += Architecture::getCompatibilityStatus();
    status += "\n\n";

    status += "=== PPC TESTS ===\n";
    status += PPCTests::runTests();
    status += "\n\n";

    status += "=== STATIC RECOMPILER TESTS ===\n";
    status += StaticRecompilerTests::runTests();
    status += "\n\n";

    status += "=== ARM64 EMITTER TESTS ===\n";
    status += ARM64EmitterTests::runTests();
    status += "\n\n";

    status += "=== BLOCK TRANSLATOR TESTS ===\n";
    status += BlockTranslatorTests::runTests();

    return env->NewStringUTF(status.c_str());
}
