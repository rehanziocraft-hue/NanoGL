# MobileGL-Dev backend integration plan

## Decision

NanoGL will use [MobileGL-Dev/MobileGL](https://github.com/MobileGL-Dev/MobileGL) as the first desktop-OpenGL implementation candidate instead of trying to recreate the entire desktop OpenGL 4.6 API in NanoGL.

NanoGL remains the project-owned runtime, Rust control/optimization layer, device policy, packaging work, and launcher integration. MobileGL is an external graphics implementation/backend dependency. This is a backend integration, not a rename, fork-by-copy, or claim that NanoGL already implements OpenGL 4.6.

## Verified upstream facts (checked 2026-12-28)

- MobileGL describes itself as a desktop OpenGL implementation targeting OpenGL 4.6 Core Profile.
- Its two Android-capable backend paths are DirectGLES (Espryt, using the device's GLES 3.x driver) and DirectVulkan (Magma, using the device's Vulkan driver).
- The upstream project is still in development and states that it does not publish prebuilt binaries; it must be built from source.
- Android builds require API 26 or newer and NDK 27.3.13750724 in the documented build.
- The upstream renderer plugin APK advertises the FCL renderer-plugin metadata, including `fclPlugin_V2`, and packages `libMobileGL.so`.
- The upstream plugin documentation explicitly describes use in FCL and other launchers that read the FCL renderer-plugin contract. This does not automatically prove compatibility with every launcher, including AmberLauncher/FTN; each adapter must be verified.
- The upstream repository is licensed under GNU LGPL-3.0. NanoGL must preserve the license, notices, source-offer/source-distribution obligations that apply to the exact distribution model, and third-party notices. Do not copy or statically incorporate upstream code without reviewing the applicable terms.

## Target architecture

```text
Minecraft Java / LWJGL
        |
Launcher-specific renderer adapter
        |
NanoGL Android runtime + Rust policy/control layer
        |
MobileGL desktop OpenGL implementation
        |
  +-----+----------------+
  |                      |
DirectGLES / Espryt   DirectVulkan / Magma
  |                      |
Android GLES driver   Android Vulkan driver
```

NanoGL must not insert its current GLES-only resolver into LWJGL as if it were a desktop OpenGL resolver. The selected MobileGL build must own the desktop GL entrypoints and context/window-system integration expected by the target launcher.

## Integration phases

### M0 — Upstream contract and licensing (this document)

- [x] Confirm upstream project, current Android build route, backend names, minimum Android API, plugin metadata, and license.
- [x] Record that upstream has no prebuilt release binaries and must be built from source.
- [x] Pin upstream commit `7a04609972a2886a55eab98e358f738dc37706ef` for the first reproducible build.
- [x] Add a reproducible CI checkout of that exact source revision (submodule/vendor integration remains a later packaging decision).

### M1 — Build and package upstream backend

- [x] Build the Android plugin from pinned upstream commit `7a04609972a2886a55eab98e358f738dc37706ef`; CI run [#52248540422](https://github.com/rehanziocraft-hue/NanoGL/actions/runs/52248540422) completed successfully (all 9 job steps passed).
- [x] Produce and verify the initial arm64-v8a plugin APK with DirectGLES as the upstream default. Artifact: `MobileGL-renderer-plugin-arm64` (artifact ID `18032590218`, 8,902,398 bytes, expires 2027-01-11); archive SHA-256 `50a116dd34e1bd59135175eb0f653db191c4e931bb81a53e70d6b7e4e7b8d799`. DirectVulkan remains opt-in and unvalidated on the target device. The release APK is unsigned because no release signing credentials were supplied; it is a build artifact, not ready for Android installation.
- [ ] Complete binary-level ELF dependency/API compatibility audit. Initial offline inspection of the produced APK confirms AArch64 ELF64, `libMobileGL.so` SONAME, DT_NEEDED dependencies (`libandroid.so`, `liblog.so`, `libvulkan.so`, `libm.so`, `libdl.so`, `libc.so`), and exported desktop `gl*`/`egl*` entrypoints with no undefined GL/EGL imports. The APK also contains `libMobileGLServer.so` and `libtrace_replay_runner.so`. This is only a static first pass: Android API-26 symbol-level compatibility, dynamic loading on device, and backend initialization remain unverified.
- [ ] Complete distribution licensing review and third-party notice inventory. The CI bundle now includes upstream `LICENSE`, `COPYING`, `COPYING.LESSER`, and pinned-build provenance; this is an initial notice bundle, not a substitute for reviewing bundled dependencies and applicable LGPL source obligations.
- [x] Keep the upstream MobileGL plugin artifact separate from NanoGL-owned libraries and runtime artifacts.

### M2 — NanoGL runtime integration

- [ ] Define a backend descriptor containing backend name, upstream commit, ABI, selected transport, and capability report.
- [ ] Verify whether the target launcher loads the FCL V2 plugin's GL/EGL paths and environment into the Minecraft process; do not duplicate-load the renderer.
- [ ] Inspect and identify a stable MobileGL runtime control/telemetry API before connecting NanoGL's Rust policy layer; no such public ABI is verified yet.
- [x] Add a private, optional NanoGL present-telemetry companion hook at MobileGL's successful EGL swap boundary. It resolves `libnanogl_control.so` beside the loaded MobileGL library with `dladdr`, falls back to process soname lookup, and uses `std::call_once` to avoid concurrent initialization races. This is a NanoGL-owned patch, not an upstream MobileGL API.
- [ ] Verify companion loading under the actual launcher's Android linker namespace and confirm the callback fires during a real Minecraft session. CI verifies source patch markers and exported ELF symbols only.
- [ ] Connect NanoGL's policy scale to a renderer-owned-thread MobileGL control endpoint. The present callback records cadence telemetry only; it does not run adaptive updates, resize MobileGL render targets, or apply render scale.
- [ ] Verify MobileGL library lifetime, GL/EGL context ownership, backend thread affinity, surface creation/destruction, and context-loss behavior under the target launcher.
- [ ] Ensure failure cleanly falls back or reports an actionable error; never silently claim NanoGL is active when MobileGL is not loaded.

### M3 — Launcher adapter

- [ ] First target a launcher whose FCL renderer-plugin contract is verified against the upstream plugin.
- [ ] Confirm exact plugin discovery metadata and native library loading paths from that launcher's source.
- [ ] Implement a separate adapter for AmberLauncher/FTN only after their runtime contracts are confirmed.
- [ ] Validate the exact LWJGL function-provider and EGL/window lifecycle path. Do not assume the plugin metadata alone completes integration.

### M4 — Minecraft validation

- [ ] Launch the selected Minecraft/Fabric version and verify GL_VENDOR, GL_RENDERER, GL_VERSION, and backend logs.
- [ ] Test startup, menus, world entry, chunk rendering, resource reload, shader behavior, resize/orientation, and shutdown.
- [ ] Run stability and memory tests on representative Adreno and Mali devices.
- [ ] Only mark Minecraft-ready after repeatable in-game validation on the supported launcher/device matrix.

## Verified Android runtime topology (pinned upstream source)

The pinned MobileGL source clarifies that the renderer plugin is not merely a standalone GLES shared library. It is an Android application package with an FCL V2 renderer declaration, Java plugin components, and native MobileGL libraries. The renderer declaration points both the GL and EGL library paths at `libMobileGL.so`, selects the `opengles3` renderer ID, and supplies `LIBGL_ES=3`. The plugin exposes `MOBILEGL_BACKEND_TYPE` as a selectable setting (`DirectGLES` by default, `DirectVulkan` as an option).

The CI build uses the upstream split-build options `mobilegl.buildDisaggregated=ON` and `mobilegl.buildDisaggregatedInproc=ON`. For the plugin build, that configures the launcher-selected `MOBILEGL_TRANSPORT=inproc` path. In this topology:

- MobileGL's OpenGL frontend runs in the Minecraft application's process.
- The backend runs on a second thread in that same process.
- MobileGL owns its GL/EGL implementation and context lifecycle; NanoGL must not create a competing EGL context or substitute its GLES-only resolver for MobileGL's desktop GL entrypoints.
- The plugin also contains server components for optional out-of-process use, but that is not the selected default for this Minecraft integration. Android window-surface restrictions make the server-window route a separate configuration, not a transparent replacement for in-process play.

This changes the integration order: first verify the FCL V2 renderer contract on a supported launcher, then define a NanoGL-owned companion/control interface that can coexist with MobileGL in the game process. Do not attempt to inject NanoGL by loading another copy of the renderer or by starting a second EGL context. No stable public MobileGL control ABI has yet been verified, so direct runtime control/telemetry wiring remains blocked pending source-level API inspection and a small interop probe.

## Device strategy

For Android 8.1/API 27 devices, the documented API 26 minimum is compatible at the Android API level. This alone does not establish GPU/driver compatibility.

- Start with DirectGLES/Espryt because it uses the device GLES 3.x driver.
- Probe Vulkan independently before exposing DirectVulkan/Magma. Do not assume Vulkan support from the GPU name alone.
- Treat arm64-v8a as the initial target; confirm the device ABI at runtime before packaging/testing.
- Keep render scale and other NanoGL performance controls separate from MobileGL backend selection until their interaction is implemented and measured.

## Important limits

- MobileGL is a dependency candidate, not proof of Minecraft compatibility on a particular device.
- MobileGL's OpenGL 4.6 target does not mean every 4.6 feature or every Minecraft shader/mod path is complete; upstream itself notes remaining development work.
- FCL-compatible plugin metadata is not a universal Android launcher ABI.
- No preview APK is considered a Minecraft test build. The project remains not Minecraft-ready until M4 passes.


### Overlay regression coverage

`tools/mobilegl_integration/test_apply_nanogl_integration.py` builds a minimal MobileGL plugin fixture, applies the NanoGL overlay twice, and verifies that the companion activity, manifest entry, CMake target, Android loader include, and successful-present callback are not duplicated. It also verifies that the failed-present path is not instrumented and that a missing upstream success-path anchor causes the overlay to fail closed. The Android plugin workflow runs this regression test before building the pinned upstream checkout. This validates source-overlay repeatability and patch drift handling; it does not replace the Android build or runtime validation.

### Live telemetry panel and adaptive-policy gate

The NanoGL tab now refreshes successful-present count and the latest present interval every 500 ms while the Activity is resumed, and removes its refresh callback on pause. The displayed cadence is explicitly a presentation interval, not GPU execution time or Minecraft FPS. Render-scale and adaptive controls remain disabled, and the Rust adaptive policy defaults off; the present callback records telemetry only. This is intentional until a renderer-owned-thread API can safely resize the actual default-framebuffer render target and resolve it to the window surface. Changing only the viewport or a stored scale value is not render scaling.


### Render-scale source investigation

The pinned DirectGLES source has been inspected for the current-surface extent path, default-framebuffer representation, backend framebuffer managers, and EGL swap boundary. The detailed findings and required renderer-owned off-screen target/resolve design are recorded in [`MOBILEGL_RENDER_SCALE_INVESTIGATION.md`](MOBILEGL_RENDER_SCALE_INVESTIGATION.md). No scale control is enabled: a correct implementation must route framebuffer-zero semantics through a per-context/per-surface target and resolve it before swap, not merely alter the viewport or a stored percentage.
