# NanoGL Rust Architecture

## Project identity

NanoGL Rust is an independent Android graphics-engine foundation. Its native core is written in Rust, with a small C++ JNI/EGL layer responsible for Android surface and OpenGL ES integration.

## Current implementation

- Rust static core built from `rust-core/`.
- Android JNI library: `libnanogl_android.so`.
- EGL window-surface lifecycle and OpenGL ES 3 preview.
- Render-scale controls for the standalone preview.
- ARM64 (`arm64-v8a`) and ARM32 (`armeabi-v7a`) Android build targets.
- Android minimum API level 26.

## Important capability boundary

The current APK is a standalone EGL/GLES preview and core-integration test. It is **not yet a Minecraft Java renderer**, does not currently translate desktop OpenGL calls for Minecraft, and does not establish shader-pack or mod compatibility. Preview FPS is not a Minecraft performance benchmark.

## Build pipeline

The workflow `.github/workflows/nanogl-rust-android.yml` builds the Rust core through cargo-ndk, links it into the Android JNI library, builds the debug APK, and checks that the ARM32 and ARM64 native libraries are packaged.

## Development roadmap

1. Keep the Rust core API stable and covered by unit tests.
2. Expand the Rust renderer core with explicit resource and command abstractions.
3. Improve EGL/GLES context, surface-loss, and device-capability handling.
4. Design a Minecraft-facing graphics compatibility interface before claiming Minecraft support.
5. Add shader and mod compatibility tests only after a working Minecraft runtime adapter exists.
6. Measure frame time, memory, and stability on physical Android devices; do not use preview FPS as an in-game result.

## Licensing

NanoGL's own project license remains in the repository. Keep licenses and notices for all third-party dependencies actually used by NanoGL Rust. No external renderer backend is bundled by this architecture.
