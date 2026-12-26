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
- [x] Add a versioned GLES 2.0 dispatch-table loader for core shader, buffer, texture, and draw entry points (native GLES only).
- [ ] Implement the Minecraft-facing OpenGL compatibility/translation ABI.
- [ ] Implement and validate OpenGL ES feature coverage against target Minecraft versions.
- [ ] Add Vulkan backend after defining a real consumer/API contract.
- [ ] Package verified ARM32/ARM64 runtime libraries and dependencies for launcher consumption.
- [ ] Integrate through each launcher's verified renderer plugin/runtime contract.
