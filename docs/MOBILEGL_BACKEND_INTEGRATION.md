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
- [x] Produce and verify the initial arm64-v8a plugin APK with DirectGLES as the upstream default. Artifact: `MobileGL-renderer-plugin-arm64` (artifact ID `18032590218`, 8,902,398 bytes, expires 2027-01-11); archive SHA-256 `50a116dd34e1bd59135175eb0f653db191c4e931bb81a53e70d6b7e4e7b8d799`. DirectVulkan remains opt-in and unvalidated on the target device.
- [ ] Complete binary-level ELF dependency/API compatibility audit. CI verifies APK minSdk 26, arm64-v8a packaging, `libMobileGL.so`, and FCL V2 metadata; this is not yet a full dependency audit.
- [ ] Complete distribution licensing review and third-party notice inventory. The CI bundle now includes upstream `LICENSE`, `COPYING`, `COPYING.LESSER`, and pinned-build provenance; this is an initial notice bundle, not a substitute for reviewing bundled dependencies and applicable LGPL source obligations.
- [x] Keep the upstream MobileGL plugin artifact separate from NanoGL-owned libraries and runtime artifacts.

### M2 — NanoGL runtime integration

- [ ] Define a backend descriptor containing backend name, upstream commit, ABI, supported API, and capability report.
- [ ] Add a controlled loader/initialization path for the MobileGL library; do not create a second competing EGL context.
- [ ] Route NanoGL telemetry/configuration to documented MobileGL settings only where semantics are understood.
- [ ] Verify library lifetime, context ownership, thread affinity, surface creation/destruction, and context-loss behavior.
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
