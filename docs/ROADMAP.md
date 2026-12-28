# NanoGL roadmap

## Backend strategy

- [x] Select MobileGL-Dev/MobileGL as the first external desktop OpenGL backend candidate.
- [x] Document upstream Android build requirements, backend choices, FCL plugin contract, and LGPL-3.0 obligations.
- [x] Pin an exact MobileGL upstream commit and add a reproducible CI source checkout.
- [ ] Build and package MobileGL for Android arm64-v8a (initially DirectGLES/Espryt); CI workflow added, build result pending.
- [ ] Verify Vulkan capability and DirectVulkan/Magma separately before enabling it.
- [ ] Add NanoGL backend descriptor, loader, lifecycle, capability reporting, and diagnostics.
- [ ] Integrate a verified launcher renderer plugin and LWJGL function-provider path.
- [ ] Validate Minecraft startup, world rendering, reload, shutdown, and stability on physical devices.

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
