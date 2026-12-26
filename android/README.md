# NanoGL Rust Android Preview

This is a standalone Rust/JNI/EGL smoke-test application, not a Minecraft renderer plugin. It links NanoGL's Rust core into the Android native library, creates an EGL window surface and OpenGL ES 3 context, draws a test frame, and reports the GPU/driver string and approximate preview-loop frame rate.

## Build

Open this `android/` directory in Android Studio (AGP 8.7.3, Gradle 8.9+, Android SDK 35, NDK 27.2.12479018, CMake 3.22.1), or use the NanoGL Rust Android APK GitHub Actions workflow.

    gradle assembleDebug

The debug APK targets `arm64-v8a` and `armeabi-v7a`. A device must expose OpenGL ES 3 to pass the preview test.

## What passing means

A successful test confirms that the Android device can load NanoGL's JNI library, link the Rust core, create an EGL window context, compile/link simple GLES 3 shaders, submit a draw call, and present frames.

It does not establish Minecraft compatibility, desktop OpenGL emulation, Iris shader-pack compatibility, Vulkan support, or performance improvements in-game. Those require a Minecraft-facing graphics translation interface and separate runtime tests.

## Performance controls

The preview app exposes render-scale choices (50%, 75%, and 100%). The selected scale is applied to an offscreen GLES 3 framebuffer and then upscaled to the Android surface. These controls demonstrate preview behavior; they do not affect Minecraft until a Minecraft-facing renderer integration exists. FPS shown is the preview loop's measured rate, not a Minecraft benchmark or a GPU timer-query measurement.
