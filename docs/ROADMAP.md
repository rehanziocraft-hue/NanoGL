# NanoGL roadmap

- [x] Cross-platform C++ core API and unit-test scaffold.
- [x] Android EGL/OpenGL ES 3 preview harness (smoke test only).
- [ ] Verify host CI and Android APK CI.
- [x] Specify Extreme Performance Mode profiles, adaptive render-scale policy, frame pacing, capability detection, and benchmark requirements (design only).
- [ ] Implement the profile/config model and unit tests.
- [ ] Add frame-time telemetry and a hysteresis-based dynamic render-scale controller.
- [ ] Extract a reusable Android surface/context module from the preview.
- [ ] Design and implement the Minecraft-facing OpenGL compatibility/translation ABI.
- [ ] Implement and validate OpenGL ES feature coverage against target Minecraft versions.
- [ ] Add Vulkan backend after defining a real consumer/API contract.
- [ ] Package verified ARM32/ARM64 libraries and dependencies.
- [ ] Integrate through TFN's renderer plugin registry after compatibility gates pass.
