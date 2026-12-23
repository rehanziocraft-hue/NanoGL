# NanoGL Android Preview

This is a GPU/EGL smoke-test application, not a Minecraft renderer plugin. It loads NanoGL's Android native library, creates an EGL window surface and OpenGL ES 3 context, draws a test triangle, and reports the GPU/driver string and approximate frame rate.

## Build

Open this android/ directory in Android Studio (AGP 8.7.3, Gradle 8.9+, Android SDK 35, NDK 27.2.12479018, CMake 3.22.1), or use GitHub Actions.

    gradle assembleDebug

The debug APK includes arm64-v8a and armeabi-v7a variants in one APK. A device must expose OpenGL ES 3 to pass the preview test.

## What passing means

A successful test confirms that the Android device can load NanoGL's JNI library, create an EGL window context, compile/link simple GLES 3 shaders, submit a draw call, and present frames.

It does not establish Minecraft compatibility, desktop OpenGL emulation, Iris shader-pack compatibility, Vulkan support, or performance improvements in-game. Those require separate backend implementations and a Minecraft-facing graphics translation interface.
