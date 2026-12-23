# MobileGlues Integration Audit

Date: 2026-12-23

## Upstream source pin

- Repository: https://github.com/MobileGL-Dev/MobileGlues
- Branch inspected: main
- Pinned commit: e341beb88fea57e9e4153d36efa0ba1333f77dc0
- Commit message: Version 2.0.1
- Core license declared by upstream: GNU LGPL-2.1-only
- Release/support documentation: https://github.com/MobileGL-Dev/MobileGlues-release

The pin is intentional: builds should use this exact commit until NanoGL explicitly updates the upstream revision after review.

## Findings from source inspection

1. The upstream core is a C++20 shared library. NanoGL's current core and Android preview are C++17. The integration must raise the native build standard for the renderer target without silently changing unrelated app code.
2. The core CMake project builds glslang and SPIRV-Cross and expects its submodules. The repository also declares Perfetto, xxHash, glslang, SPIRV-Cross, and flat_hash_map submodules.
3. The Android core links Android and log system libraries. The CMake project has platform-specific link behavior; it must be built as its own configured project or through a wrapper that preserves its source-root assumptions. A naive add_subdirectory from NanoGL's current Android CMake file is not yet validated.
4. The upstream code provides an EGL frontend, desktop GL entry points, GLES loader, shader translation, state tracking, and rendering wrappers. This is a much closer starting point for Minecraft Java compatibility than NanoGL's current preview triangle.
5. The NanoGL preview remains a separate EGL/GLES demo. Its FPS counter must not be presented as Minecraft game performance.
6. NanoGL's current Android app targets API 26 and declares arm64-v8a and armeabi-v7a. Upstream Android build requirements and the exact ABI outputs must be verified against both targets in CI before publishing.

## Integration architecture

Keep these layers distinct:

- Upstream layer: pinned MobileGlues core and its third-party dependencies, retaining upstream history and notices.
- NanoGL adapter: NanoGL-owned configuration defaults, diagnostics, profile mapping, and launcher-facing metadata.
- TFN integration: only register NanoGL after its native library exports the exact symbols and lifecycle expected by TFN's renderer loader.
- Preview app: remain a separate diagnostic surface and never masquerade as the Minecraft runtime.

## Required next implementation steps

1. Create a GitHub fork of MobileGL-Dev/MobileGlues under the NanoGL owner's account, preserving upstream history. The available GitHub connection used for this audit has read access to upstream but no permission to create a fork, so this action remains pending.
2. Add a pinned upstream remote/submodule or a reproducible source-sync workflow using commit e341beb88fea57e9e4153d36efa0ba1333f77dc0.
3. Build the unmodified core for Android arm64-v8a first, then armeabi-v7a. Capture all CMake, compiler, linker, and symbol-export failures.
4. Verify exported GL/EGL symbols, JNI/native packaging, runtime loader expectations, and dependency resolution.
5. Add NanoGL-owned settings and telemetry only after the unmodified core builds.
6. Test Minecraft launch through TFN, then run a controlled device matrix including the Vivo 1807 / Adreno 505. GLES capability detection is a prerequisite; device compatibility is not guaranteed.
7. Record in-game FPS, frame-time percentiles, memory use, shader/mod compatibility, and crash logs. Do not use standalone preview FPS as a substitute.

## Current verified status

- MobileGlues selected as NanoGL's base: yes.
- Upstream main commit pinned for evaluation: yes, e341beb88fea57e9e4153d36efa0ba1333f77dc0.
- Upstream source copied or forked into the NanoGL repository: no.
- Android native build of MobileGlues from NanoGL CI: not run.
- NanoGL Minecraft runtime adapter: not implemented.
- TFN launch test: not run.
