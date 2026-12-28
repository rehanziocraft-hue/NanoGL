# Single-APK NanoGL + MobileGL integration

## Product target

Ship one Android APK that is both:
- the FCL V2 renderer plugin selected by a supported Minecraft launcher; and
- the NanoGL control/telemetry host for the selected MobileGL backend.

This is one installable package, not two APKs merged at ZIP level and not a bundle containing two installers.

## Chosen ownership model

Use the pinned MobileGL Android plugin application as the packaging and renderer-plugin base. It already owns the FCL V2 manifest contract, renderer configuration, plugin activities, native library packaging, and MobileGL EGL/GL lifecycle.

Bring NanoGL into that same Android application as an embedded engine/control module:
- keep NanoGL Rust policy, device profile, frame telemetry, and configuration APIs;
- expose NanoGL controls through the plugin's existing UI/navigation rather than shipping a second launcher activity/application;
- package NanoGL-owned JNI/native libraries inside the same APK under the matching ABI;
- use a narrow, versioned control interface to configure/query MobileGL only where upstream exposes a stable setting or API;
- keep MobileGL as the sole desktop OpenGL implementation and sole owner of the renderer EGL/GL context.

## Non-goals / safety rails

- Do not merge two already-built APK files or manually concatenate ZIP contents.
- Do not load a second copy of libMobileGL.so.
- Do not create a competing EGL context from NanoGL.
- Do not pass NanoGL's GLES-only resolver to LWJGL as a desktop OpenGL resolver.
- Do not claim that a combined package is Minecraft-ready until launcher discovery, Minecraft process loading, GL capability negotiation, world rendering, reload, and shutdown are validated.
- Do not enable DirectVulkan on the target device until a real Vulkan capability and stability probe passes.

## Build integration sequence

1. Pin the upstream MobileGL source revision and retain its LGPL-3.0 notices.
2. Reuse the upstream Android plugin application module as the single application module. Merge NanoGL's Rust/native code as library modules/source sets, not as a second Android application.
3. Consolidate Gradle settings so there is exactly one com.android.application module and one application ID. Keep fclPlugin_V2 metadata and libMobileGL.so paths intact.
4. Build NanoGL Rust core for each packaged ABI and place its JNI library in the same APK. The first target is arm64-v8a; ARM32 is a separate compatibility milestone.
5. Add NanoGL configuration and diagnostics to the plugin UI. Do not duplicate MobileGL's existing backend selector; NanoGL may expose validated performance profiles and report which upstream controls they map to.
6. Add CI checks for a single APK containing the FCL V2 manifest metadata, libMobileGL.so, NanoGL native library, Rust core integration, and all required licenses.
7. Validate the APK on a supported launcher and real Minecraft runtime before declaring completion.

## Acceptance criteria

- Exactly one APK artifact and one Android application ID.
- Exactly one FCL V2 renderer declaration.
- One copy of MobileGL's renderer library per ABI.
- NanoGL Rust/native engine libraries are packaged and callable from the same process.
- MobileGL remains the only desktop GL/EGL implementation; no second EGL context is created by NanoGL.
- CI verifies manifest, ABI set, native libraries, ELF dependencies, and license inventory.
- Launcher discovery and Minecraft runtime tests pass before the project is labelled Minecraft-ready.

## Current state

- [x] Upstream MobileGL arm64 plugin APK built and statically verified as a separate upstream artifact.
- [x] Pinned upstream source revision and plugin contract inspected.
- [x] In-process renderer topology documented: MobileGL frontend and backend share the Minecraft process, with backend work on a second thread.
- [x] NanoGL native module ownership boundary documented and implemented: MobileGL retains EGL/GL ownership; NanoGL is embedded as a policy/control library.
- [x] Add an embeddable Android CMake module that builds the NanoGL Rust static library and packages a JNI control library without creating an EGL context.
- [x] Add a NanoGL diagnostics/control screen and navigation entry to the MobileGL plugin application through an idempotent CI overlay script.
- [x] Extend CI to assemble one plugin APK with both `libMobileGL.so` and `libnanogl_control.so`, then verify both native libraries.
- [ ] Pass the combined APK build and native-library audit on CI.
- [ ] Connect NanoGL policy changes to a supported MobileGL runtime control API; current scale/adaptive controls update NanoGL policy only and do not yet affect Minecraft rendering.
- [ ] Validate launcher discovery and Minecraft runtime.
