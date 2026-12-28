#include <jni.h>
#include "nanogl_rust_core.h"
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
