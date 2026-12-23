# NanoGL

**An independent graphics-renderer foundation for Minecraft on Android.**

NanoGL is being developed as a standalone renderer project, with a long-term goal of supporting both OpenGL ES and Vulkan through a selectable backend architecture. It is intended to be usable by TFN Launcher and, eventually, other compatible launchers.

> **Status: Early development — architecture scaffold only.**
>
> This repository does not yet contain a working Minecraft renderer, shader pipeline, Vulkan implementation, automatic GPU-time-based scaling, or launcher integration. The performance controls currently apply to the standalone preview app only. The current code establishes a small, buildable C++ core so those pieces can be added and tested incrementally.

## Project goals

- Independent renderer core, not tied to one launcher.
- Backend selection API for OpenGL ES and Vulkan.
- Android-first design, with ARM32/ARM64 support to be validated on real devices.
- Clear capability reporting and graceful handling of unavailable backends.
- A testable, modular codebase before Minecraft integration.

## Current foundation

- C++17 static library and backend-selection API.
- Android JNI/EGL OpenGL ES 3 preview application for ARM64 and ARM32.
- Preview reports the actual GPU/driver string and measured preview-loop FPS.
- Working Eco, Balanced, Extreme, and Unlimited preview profiles with FPS caps.
- Working offscreen GLES render target with selectable render scale (preview only).
- CMake and Gradle build configuration plus GitHub Actions workflows.

## Planned development

1. Core API, build system, and unit tests.
2. Android platform layer and OpenGL ES context/device integration.
3. Resource management, command submission, and frame lifecycle.
4. Vulkan backend behind a build-time feature flag.
5. Shader/resource compatibility and performance profiling.
6. Integration adapter for TFN Launcher.
7. Device testing across supported Android versions and ARM ABIs.

## Build the core

Requires CMake 3.16+ and a C++17 compiler.

```sh
cmake -S . -B build
cmake --build build
```

The root build is platform-independent and builds the C++ core/tests only. The separate `android/` project builds a GLES 3 EGL preview APK; it is a GPU smoke test, not a Minecraft renderer.

## Repository layout

```text
include/nanogl/       Public C++ API
src/                  Core implementation
docs/                 Architecture and development notes
```

## Android preview test

See [android/README.md](android/README.md) to build and install the test APK. A successful preview validates EGL/GLES 3 context creation and basic draw/present on the device. It does not validate Minecraft compatibility or Vulkan.

## Contributing

Please open an issue before proposing major API or architecture changes. Keep platform-specific graphics code behind backend interfaces and include build/test notes with pull requests.

## License

Apache-2.0. See [LICENSE](LICENSE).
