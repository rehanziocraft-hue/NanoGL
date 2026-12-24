# Minecraft Android Runtime Contract

Status: integration work in progress. This document is an implementation contract, not a claim that NanoGL already renders Minecraft.

## Target runtime

TFN Launcher is the first target. Its current renderer flow is based on the FCL/Zalith renderer plugin model. During game startup it:

1. Resolves a renderer descriptor from `NuxRendererRegistry`.
2. Sets `POJAV_NATIVEDIR`, `POJAV_RENDERER`, and `SDL_OPENGL_LIBRARY`.
3. Sets `POJAVEXEC_EGL` and `SDL_EGL_LIBRARY` when an EGL library is specified.
4. Adds a renderer plugin's `nativeLibraryDir` to the native linker paths.
5. Resolves and preloads ELF dependencies, then loads the renderer GL and EGL shared objects with the launcher's native bridge.
6. Applies renderer-specific environment variables before starting the game JVM.

NanoGL must meet this ABI and loading contract. Merely adding a renderer item to the launcher's UI is not sufficient.

## Required native responsibilities

The runtime adapter must provide the exact GL/EGL entry points expected by the target runtime, and must correctly handle EGL display initialization and termination, EGL config selection, context creation/binding/destruction, window-surface creation/resize/recreation/destruction, buffer swap/presentation, GL procedure lookup and extension exposure, dependency loading, and thread ownership.

The standalone preview's Activity-owned EGL context is not reusable as the Minecraft runtime adapter. Minecraft creates and uses its own rendering lifecycle through the Android LWJGL/SDL bridge.

## Layer boundaries

- **MobileGlues upstream:** compatibility implementation and its own GL/EGL behavior. Pin an exact commit and preserve LGPL-2.1-only notices.
- **NanoGL native adapter:** NanoGL-owned integration layer. It may configure and observe the upstream backend, but must not pretend to replace GL entry points until ABI forwarding is implemented and tested.
- **Rust Core:** policy/configuration, capability reporting, render-scale decisions, and diagnostics. Keep it out of hot GL calls unless profiling proves the FFI overhead is acceptable.
- **MobileGL:** a separate possible backend. Its independently built .so is not automatically compatible with MobileGlues and must not be loaded as if it were a drop-in patch.
- **TFN plugin package:** per-ABI shared libraries plus correct plugin metadata and dependency closure.

## Implementation gates

### Gate A — Upstream build
- Build the pinned MobileGlues source for arm64-v8a and armeabi-v7a.
- Verify ELF machine, minimum Android API, exported symbols, DT_NEEDED dependencies, and runtime load order.
- Retain upstream source/license notices and exact source revision.

### Gate B — Runtime ABI
- Capture the exact runtime GL/EGL symbol and procedure-lookup contract.
- Implement the adapter without depending on the preview Activity.
- Test context and surface lifecycle using a runtime-shaped harness.

### Gate C — NanoGL features
- Connect Rust Core through a stable C ABI.
- Add capability checks and conservative configuration defaults.
- Render-scale support must use the game's actual framebuffer path; scaling the preview surface is not sufficient.
- Do not advertise unsupported GL/GLSL versions or extensions.

### Gate D — Launcher packaging
- Produce FCL/Zalith-compatible plugin metadata.
- Package only the correct ABI libraries and all required dependencies.
- Keep the existing TFN renderers available as fallback.
- Register NanoGL in TFN only after the native self-test succeeds.

### Gate E — Game validation
- Launch Minecraft 1.21.1 to the title screen, then load a world.
- Capture latestlog, native linker output, crash reports, memory, and frame-time percentiles.
- Test arm64 and arm32 independently.
- Run physical-device validation on Adreno 505 / Android 8.1 before claiming support.

## Current verified baseline

- NanoGL preview APK builds for arm64-v8a and armeabi-v7a.
- The preview owns its own EGL/GLES context and draws a diagnostic scene.
- MobileGlues was packaged in the preview APK but is not connected to NanoGL's Minecraft rendering path.
- MobileGL is built separately and is not integrated as a NanoGL backend.
- NanoGL's public C++ Renderer currently reports BackendUnavailable.
- No NanoGL Minecraft runtime launch has passed.

## Acceptance criteria

NanoGL is considered Minecraft-integrated only when the target launcher loads the plugin, the runtime self-test passes, Minecraft 1.21.1 reaches the title screen and loads a world through NanoGL, and the logs confirm the intended libraries and backend were active. Standalone preview FPS is never reported as Minecraft FPS.

Tracking issue: https://github.com/rehanziocraft-hue/NanoGL/issues/1
