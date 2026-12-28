# NanoGL roadmap

## Backend strategy

- [x] Select MobileGL-Dev/MobileGL as the desktop OpenGL backend.
- [x] Pin upstream MobileGL commit 7a04609972a2886a55eab98e358f738dc37706ef and document its Android plugin contract and LGPL-3.0 obligations.
- [x] Build and verify the separate upstream arm64 DirectGLES plugin artifact in CI (not yet NanoGL-integrated).
- [x] Inspect FCL V2 metadata and document MobileGL's in-process renderer topology.
- [x] Define the single-APK product architecture in docs/SINGLE_APK_INTEGRATION.md.
- [ ] Convert the upstream MobileGL plugin app into the sole Android application module for NanoGL+MobileGL.
- [ ] Embed NanoGL Rust/native engine libraries and expose NanoGL controls in the plugin UI.
- [ ] Add combined-APK CI checks for one package, FCL V2 metadata, ABI/library presence, and license inventory.
- [ ] Verify launcher discovery and the MobileGL/LWJGL path with the supported launcher.
- [ ] Validate Minecraft startup, world rendering, reload, shutdown, and stability on physical devices.
- [ ] Verify Vulkan capability and DirectVulkan/Magma separately before enabling it.

## NanoGL-owned foundation

- [x] Cross-platform C++ core API and unit-test scaffold.
- [x] Android EGL/OpenGL ES 3 preview harness (smoke test only).
- [x] Verify host CI and Android ARM32/ARM64 APK CI.
- [x] Specify performance profiles, adaptive render-scale policy, frame pacing, capability detection, and benchmark requirements (design/foundation).
- [x] Implement preview profile selection and FPS caps (Android preview only).
- [x] Add fixed render-scale selection using an offscreen GLES framebuffer in the Android preview.
- [ ] Add GPU-timed adaptive render scale, frame-time percentile telemetry, and thermal-aware policy.
- [ ] Extract a reusable Android surface/context module from the preview.
- [x] Define versioned host-context runtime ABI and GLES procedure-address resolver (GLES bridge only).
- [x] Add versioned GLES dispatch table with explicit framebuffer, VAO, texture, instanced draw, shader, buffer, and state capability groups (native GLES only).
- [x] Add portable desktop OpenGL backend registration ABI with capability validation and backend-owned proc resolver (registration boundary only).
- [x] Add conservative GLSL ES preparation and limited legacy token rewriting (not a full translator).
- [x] Add context-scoped GL object-name registry and frontend state tracking foundations.
- [x] Enforce context/thread affinity in frontend state and test wrong-thread rejection.
- [x] Add GLES-backed wrappers for a limited set of GL resource, shader, state, query, and draw operations.
- [x] Add adapter-neutral host EGL session ABI with thread-affinity checks, EGL identity validation, context-loss notification, and transactional rebind (bridge only).
- [x] Add LWJGL function-provider bridge boundary and proc-set validation (bridge only; not a working Minecraft provider).
- [ ] Continue only the NanoGL compatibility work that remains necessary around the selected MobileGL backend; avoid duplicating complete desktop OpenGL implementation work.
- [ ] Package verified runtime dependencies and preserve all upstream license notices.
