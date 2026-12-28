# NanoGL

**An Android-first Minecraft renderer integration project.**

NanoGL keeps its own Rust runtime, device policy, performance controls, and launcher adapters. For desktop OpenGL compatibility, the project has selected [MobileGL-Dev/MobileGL](https://github.com/MobileGL-Dev/MobileGL) as its first external backend candidate, rather than reimplementing the full desktop OpenGL API from scratch.

> **Status: Early development — backend integration planning, not Minecraft-ready.**
>
> The current NanoGL preview and native compatibility work are not yet a working Minecraft Java renderer. MobileGL is an upstream dependency that must be pinned, built, packaged, and connected to a verified launcher runtime before Minecraft can use it through NanoGL.

## Project architecture

- **NanoGL Rust/runtime:** project-owned runtime, device capability policy, configuration, telemetry, and performance controls.
- **MobileGL backend:** desktop OpenGL implementation candidate, with DirectGLES (Espryt) and DirectVulkan (Magma) backends.
- **Launcher adapters:** launcher-specific discovery, library loading, LWJGL function-provider, and EGL/window lifecycle integration.
- **Validation:** in-game tests on each supported launcher, Android version, GPU, and Minecraft version.

See [MobileGL backend integration plan](docs/MOBILEGL_BACKEND_INTEGRATION.md) for verified upstream details, licensing notes, integration phases, and readiness criteria.

## Current foundation

- Rust core with frame-time/render-scale policy primitives.
- Android JNI/EGL/GLES preview harness.
- Versioned native runtime/session boundaries and GLES dispatch.
- Desktop-GL registration and LWJGL provider bridge boundaries (not a completed GL implementation).
- CI coverage for native tests and Android ARM builds.

These foundations do not yet prove Minecraft compatibility. The current NanoGL GLES-only proc resolver must not be presented to LWJGL as a desktop OpenGL resolver.

## Backend decision

MobileGL is the first external desktop OpenGL backend candidate. The initial integration target is an arm64 Android build using DirectGLES/Espryt. DirectVulkan/Magma is conditional on a successful Vulkan capability probe. Upstream currently requires building from source and is licensed under LGPL-3.0; its exact commit and distribution obligations must be handled before bundling it.

## Minecraft-ready criteria

NanoGL is not Minecraft-ready until all of the following are verified:

1. A pinned MobileGL source revision builds for the target Android ABI.
2. The backend is packaged with correct native dependencies and license notices.
3. A real launcher adapter loads it through the launcher's documented contract.
4. LWJGL desktop GL function resolution and EGL/window/context lifecycle work end-to-end.
5. Minecraft launches, enters a world, renders reliably, and shuts down cleanly on the supported device matrix.

## Build the NanoGL core

Requires Rust, Cargo, and CMake.

```sh
cmake -S . -B build
cmake --build build
```

The root build compiles the platform-independent support layer and tests. The separate `android/` project builds the NanoGL Android preview APK; that APK is a development harness, not a Minecraft renderer.

## Repository layout

```text
rust-core/            NanoGL Rust core
include/nanogl/       Public native API
src/                  Native support implementation
android/              Android JNI/EGL preview app
docs/                 Architecture and integration plans
```

## License

NanoGL-owned code: Apache-2.0. MobileGL and any bundled third-party components retain their respective upstream licenses and notices; see the integration plan before distributing a combined package.
