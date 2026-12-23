# NanoGL roadmap

- [x] Cross-platform C++ core API and unit-test scaffold.
- [x] Android EGL/OpenGL ES 3 preview harness (smoke test only).
- [ ] Verify host CI and Android APK CI.
- [x] Specify Extreme Performance Mode profiles, adaptive render-scale policy, frame pacing, capability detection, and benchmark requirements (design only).
- [x] Implement Eco/Balanced/Extreme/Unlimited preview profile selection and FPS caps (Android preview).
- [x] Add fixed render-scale selection using an offscreen GLES framebuffer in the Android preview.\n- [ ] Add GPU-timed adaptive render scale, frame-time percentile telemetry, and thermal-aware policy.
- [ ] Extract a reusable Android surface/context module from the preview.
- [ ] Design and implement the Minecraft-facing OpenGL compatibility/translation ABI.
- [ ] Implement and validate OpenGL ES feature coverage against target Minecraft versions.
- [ ] Add Vulkan backend after defining a real consumer/API contract.
- [ ] Package verified ARM32/ARM64 libraries and dependencies.
- [ ] Integrate through TFN's renderer plugin registry after compatibility gates pass.
