# NanoGL Hybrid Backend Integration

## Goal

NanoGL evaluates MobileGlues and MobileGL as two independent native rendering backends. They are not merged by copying their source files into one target or linking both libraries into one executable.

## Source roles

- **MobileGlues**: primary compatibility backend for Minecraft Java Edition on Android. Upstream describes it as an OpenGL implementation over host OpenGL ES 3.x, intended with Minecraft Java Edition in mind.
- **MobileGL**: separate desktop OpenGL implementation with multiple backend options, including direct OpenGL ES and Vulkan.
- **NanoGL Rust Core**: NanoGL-owned orchestration and diagnostics. It must not pretend to translate Minecraft OpenGL calls until a real adapter exists.
- **NanoGL Android layer**: owns backend discovery, selection, loading, diagnostics, and future launcher-facing integration.

## Why the native libraries remain separate

Both projects implement desktop GL/EGL-facing entry points. Linking both implementations into the same process with overlapping exported symbols can cause symbol interposition and loader conflicts. The safe first integration shape is to build and package each backend independently, then select exactly one backend at runtime through an explicit loader/adapter contract. Do not load both into one process until symbol namespaces, EGL ownership, and context lifecycle have been proven compatible.

## Build workflow

- `.github/workflows/mobileglues-core-android.yml` builds the pinned MobileGlues core for `arm64-v8a` and `armeabi-v7a`.
- `.github/workflows/mobilegl-backend-android.yml` builds MobileGL for the same ABIs from its upstream Android Gradle/CMake project.
- The workflows upload separate backend artifacts. They do not yet produce a combined launcher plugin or a Minecraft-ready NanoGL APK.

## ABI and device constraints

Both upstream build instructions require Android API 26 or newer. The user's vivo 1807 / Android 8.1 is API 27, but that alone does not guarantee GPU support: the device must expose the graphics capabilities required by the selected backend. MobileGlues targets host OpenGL ES 3.x; MobileGL has a broader desktop OpenGL 4.6 implementation target and its Android path must be tested independently. Do not assume Vulkan is available on the target device.

## Licensing

- MobileGlues core: GNU LGPL-2.1.
- MobileGL: GNU LGPL-3.0.
- NanoGL's Apache-2.0 license does not replace either upstream license. Keep each upstream license and notices with its corresponding binary, identify the exact source revision, and provide the corresponding source/modifications as required by the applicable LGPL when distributing binaries.

## Acceptance gates

1. Build both upstream libraries separately for ARM64 and ARM32.
2. Verify ELF architecture and exported symbols for each artifact.
3. Add a NanoGL-owned backend loader that loads only one backend per renderer session.
4. Verify that NanoGL Rust Core remains connected to NanoGL-owned adapter code, not by patching upstream renderer internals prematurely.
5. Integrate the launcher plugin contract only after the loader ABI and metadata format are confirmed.
6. Test on a real Minecraft instance, first without shaders, then with a small compatibility test set.
7. Record crashes, memory use, frame-time percentiles, and GPU/driver strings. Preview-app FPS is not a Minecraft benchmark.

## Current status

- Source archives supplied by the user: MobileGL source archive and MobileGlues release/documentation archive.
- MobileGlues core source: upstream repository is available separately; the supplied release archive is documentation/support data, not the engine source tree.
- MobileGlues Android core build workflow: present in NanoGL.
- MobileGL Android backend build workflow: added on this branch; awaiting CI execution.
- Runtime hybrid loader: not implemented.
- Combined NanoGL Minecraft APK: not available yet.
- No Profile feature is planned or included.
