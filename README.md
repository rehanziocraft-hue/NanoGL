# NanoGL Rust

**An independent Rust graphics-engine foundation for Android.**

NanoGL Rust is being developed as a standalone native graphics project, with an Android-first architecture and a small JNI/EGL layer around its Rust core. It is intended to become a foundation for future launcher integration.

> **Status: Early development — standalone preview and core integration only.**
>
> This repository does not yet contain a working Minecraft Java renderer, desktop OpenGL compatibility layer, Minecraft shader pipeline, Vulkan implementation, or verified launcher integration. The Android preview validates the current Rust/JNI/EGL/GLES path only.

## Project goals

- Independent Rust renderer core.
- Android-first design with ARM32 and ARM64 build targets.
- Explicit graphics capability reporting and graceful handling of unavailable features.
- Stable native API and modular architecture.
- A testable foundation before Minecraft integration.

## Current foundation

- Rust static core in `rust-core/`.
- Android JNI/EGL layer using OpenGL ES 3.
- Standalone preview app that reports the GPU/driver string and preview-loop FPS.
- Offscreen GLES render target with selectable render scale (preview only).
- CMake and Gradle build configuration.
- GitHub Actions build for ARM64 and ARM32.

## Planned development

1. Stabilize the Rust core API and unit tests.
2. Improve Android EGL/GLES context and surface lifecycle handling.
3. Add resource management and renderer command abstractions.
4. Design a Minecraft-facing graphics compatibility interface.
5. Add shader/resource compatibility tests after the runtime adapter exists.
6. Integrate with a launcher only after its native renderer contract is implemented and verified.
7. Test stability, memory use, and frame times on physical Android devices.

## Build the core

Requires Rust, Cargo, and CMake.

```sh
cmake -S . -B build
cmake --build build
```

The root build compiles the platform-independent C++ support layer and tests. The separate `android/` project builds the Rust core and Android GLES preview APK.

## Repository layout

```text
rust-core/            NanoGL Rust core
include/nanogl/       Public native API
src/                  Native support implementation
android/              Android JNI/EGL preview app
docs/                 Architecture and development notes
```

## Android preview test

See [android/README.md](android/README.md) to build and install the test APK. A successful preview validates Rust-core linkage, EGL/GLES 3 context creation, and basic draw/present on the device. It does not validate Minecraft compatibility or in-game performance.

## Contributing

Please open an issue before proposing major API or architecture changes. Keep Android-specific code behind clear interfaces and include build/test notes with pull requests.

## License

Apache-2.0. See [LICENSE](LICENSE).
