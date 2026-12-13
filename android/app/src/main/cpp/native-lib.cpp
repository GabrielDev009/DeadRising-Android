
#include <jni.h>
#include <string>

extern "C"
JNIEXPORT jstring JNICALL
Java_com_gabrieldead_risingandroid_MainActivity_getNativeStatus(
    JNIEnv* env,
    jobject /* this */
) {
    const std::string status =
        "DEAD RISING ANDROID\n"
        "NATIVE C++ LAYER READY\n"
        "NDK + JNI";

    return env->NewStringUTF(status.c_str());
}
