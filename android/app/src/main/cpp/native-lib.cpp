
#include <jni.h>
#include <string>

#include "architecture.h"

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

    status += "STATUS:\n";
    status += Architecture::getCompatibilityStatus();

    return env->NewStringUTF(status.c_str());
}
