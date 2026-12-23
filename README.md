# NanoGL

**An independent graphics-renderer foundation for Minecraft on Android.**

NanoGL is being developed as a standalone renderer project, with a long-term goal of supporting both OpenGL ES and Vulkan through a selectable backend architecture. It is intended to be usable by TFN Launcher and, eventually, other compatible launchers.

> **Status: Early development — architecture scaffold only.**
>
> This repository does not yet contain a working Minecraft renderer, shader pipeline, Vulkan implementation, or launcher integration. The current code establishes a small, buildable C++ core so those pieces can be added and tested incrementally.

## Project goals

- Independent renderer core, not tied to one launcher.
- Backend selection API for OpenGL ES and Vulkan.
- Android-first design, with ARM32/ARM64 support to be validated on real devices.
- Clear capability reporting and graceful handling of unavailable backends.
- A testable, modular codebase before Minecraft integration.

## Current foundation

- C++17 static library.
- Renderer/backend interfaces and backend selection policy.
- Explicit `Unavailable` result until a platform backend is implemented.
- CMake build configuration.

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

The default build is platform-independent and does not require Android NDK or Vulkan SDK. It builds the core API only; it does not render frames.

## Repository layout

```text
include/nanogl/       Public C++ API
src/                  Core implementation
docs/                 Architecture and development notes
```

## Contributing

Please open an issue before proposing major API or architecture changes. Keep platform-specific graphics code behind backend interfaces and include build/test notes with pull requests.

## License

Apache-2.0. See [LICENSE](LICENSE).
