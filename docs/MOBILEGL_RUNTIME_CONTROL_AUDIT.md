# MobileGL runtime control and telemetry audit

## Pinned source inspected

- Repository: `MobileGL-Dev/MobileGL`
- Commit: `7a04609972a2886a55eab98e358f738dc37706ef`
- Files inspected:
  - `MobileGL/Config.h`
  - `MobileGL/ConfigLoader.cpp`
  - `MobileGL/Init.h`
  - `MobileGL/Init.cpp`
  - `MobileGL/MG_Impl/EGLImpl/EGLImpl.cpp`
  - `MobileGL/MG_Backend/DirectGLES/DirectGLES.h`

## Findings

1. MobileGL reads its accepted environment/configuration settings in `MG_ConfigLoader::Init()`, called from `MobileGL::Initialize()`. The configuration loader documents environment variables as the highest-priority source. These settings are initialized as part of renderer initialization; this is not evidence of a live, thread-safe control API that NanoGL can call after startup.
2. The inspected EGL implementation contains a built-in FPS log path. It is enabled with `MOBILEGL_FPS_LOG=1` or, on Android, `debug.mobilegl.fps_log=1`. The log reports an approximately two-second aggregate: presented frames, mean frame time, and presenting-thread CPU time per frame.
3. That FPS facility is diagnostic logging, not a callback or structured telemetry ABI. Parsing logcat would be a fragile integration and must not be treated as the final live frame-control interface.
4. The inspected DirectGLES headers expose backend/context/surface operations internally, but these are implementation internals, not a supported public NanoGL control contract. Calling them by linking a second copy of MobileGL internals would risk ABI, lifetime, and context-thread violations.
5. MobileGL owns EGL initialization, context switching, surfaces, and presentation. NanoGL must not create a competing EGL context or intercept the renderer with its GLES-only proc resolver.

## Integration decision

Do not connect NanoGL's adaptive render-scale policy to the FPS log by scraping text, and do not call internal MobileGL backend functions from the separate NanoGL JNI library.

The next valid engineering step is to define a small, versioned companion ABI at the MobileGL frontend/presentation boundary, upstreamed or maintained as an explicit integration patch. It should expose only:
- ABI version and capability query;
- a frame-present notification carrying monotonic frame timing;
- a validated render-scale request applied on the renderer-owned thread and at a documented safe frame boundary;
- lifecycle notifications for renderer init, surface/context loss, and shutdown.

The ABI must define ownership, thread affinity, synchronization, error behavior, and what happens when NanoGL is absent. Until that boundary exists and is exercised in the actual plugin process, the Rust policy core remains a standalone control module and must not be advertised as controlling Minecraft rendering.

## Status

Source inspection completed for the pinned revision. A stable public live-control ABI was **not found** in the inspected sources. No live frame callback or render-scale control has been implemented. This audit is not Minecraft runtime validation.
