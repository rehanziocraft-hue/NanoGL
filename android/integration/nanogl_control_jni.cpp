#include <jni.h>
#include <cstdint>
#include "nanogl_rust_core.h"

// Called by the MobileGL EGL present boundary after a successful swap.
// The argument is the interval between successful presents, not GPU execution time.
extern "C" __attribute__((visibility("default")))
void nanogl_mobilegl_on_present(uint64_t present_interval_ns) {
    if (present_interval_ns == 0) return;
    nanogl_core_record_frame(present_interval_ns);
    // Present cadence is telemetry only; do not mutate scale before a live backend endpoint exists.
}

extern "C" JNIEXPORT jint JNICALL
Java_top_mobilegl_plugin_NanoGLControl_nativeGetAbiVersion(JNIEnv*, jclass) {
    return static_cast<jint>(nanogl_core_abi_version());
}
extern "C" JNIEXPORT jfloat JNICALL
Java_top_mobilegl_plugin_NanoGLControl_nativeGetScale(JNIEnv*, jclass) {
    return static_cast<jfloat>(nanogl_core_get_scale());
}
extern "C" JNIEXPORT jfloat JNICALL
Java_top_mobilegl_plugin_NanoGLControl_nativeSetScale(JNIEnv*, jclass, jfloat scale) {
    return static_cast<jfloat>(nanogl_core_set_scale(static_cast<float>(scale)));
}
extern "C" JNIEXPORT jboolean JNICALL
Java_top_mobilegl_plugin_NanoGLControl_nativeIsAdaptive(JNIEnv*, jclass) {
    return nanogl_core_is_adaptive() ? JNI_TRUE : JNI_FALSE;
}
extern "C" JNIEXPORT void JNICALL
Java_top_mobilegl_plugin_NanoGLControl_nativeSetAdaptive(JNIEnv*, jclass, jboolean enabled) {
    nanogl_core_set_adaptive(enabled == JNI_TRUE);
}
extern "C" JNIEXPORT jlong JNICALL
Java_top_mobilegl_plugin_NanoGLControl_nativeGetFrameCount(JNIEnv*, jclass) {
    return static_cast<jlong>(nanogl_core_frame_count());
}
extern "C" JNIEXPORT jlong JNICALL
Java_top_mobilegl_plugin_NanoGLControl_nativeGetLastFrameTimeNs(JNIEnv*, jclass) {
    return static_cast<jlong>(nanogl_core_last_frame_time_ns());
}
