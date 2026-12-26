# NanoGL roadmap

- [x] Cross-platform C++ core API and unit-test scaffold.
- [x] Android EGL/OpenGL ES 3 preview harness (smoke test only).
- [x] Verify host CI and Android ARM32/ARM64 APK CI.
- [x] Specify Extreme Performance Mode profiles, adaptive render-scale policy, frame pacing, capability detection, and benchmark requirements (design only).
- [x] Implement Eco/Balanced/Extreme/Unlimited preview profile selection and FPS caps (Android preview).
- [x] Add fixed render-scale selection using an offscreen GLES framebuffer in the Android preview.
- [ ] Add GPU-timed adaptive render scale, frame-time percentile telemetry, and thermal-aware policy.
- [ ] Extract a reusable Android surface/context module from the preview.
- [x] Define versioned host-context runtime ABI and GLES procedure-address resolver (bridge foundation only).
- [x] Add a versioned GLES dispatch table with grouped capability reporting for shader/program, buffers, textures, vertex input, uniforms, and draw/state functions (native GLES only).
- [ ] Implement the Minecraft-facing desktop OpenGL compatibility/translation ABI.
- [x] Add a conservative GLSL ES 3.00 version/precision preamble adapter (not full translation).\n- [x] Add a context-scoped GL object-name registry with generation invalidation on context loss (foundation only).\n- [ ] Implement desktop GLSL-to-GLES translation, desktop-only syntax conversion, and driver-backed shader validation.
- [ ] Implement and validate OpenGL ES feature coverage against target Minecraft versions.
- [ ] Add Vulkan backend after defining a real consumer/API contract.
- [ ] Package verified ARM32/ARM64 runtime libraries and dependencies for launcher consumption.
- [ ] Integrate through each launcher's verified renderer plugin/runtime contract.
