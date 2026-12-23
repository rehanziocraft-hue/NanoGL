# TFN Launcher Integration Plan

## Current compatibility boundary

NanoGL is not yet a Minecraft renderer. The current Android APK creates its own EGL context and draws a preview scene. The public C++ `Renderer` API currently reports `BackendUnavailable` because no platform backend is registered.

TFN Launcher selects renderers through `NuxRendererRegistry` and passes the selected native library, EGL library, and environment variables to its Minecraft runtime. A renderer entry in the launcher registry is therefore not sufficient: the native library must implement the graphics ABI expected by the runtime.

## Required architecture

The integration must keep three layers separate:

1. **NanoGL core** — backend selection, capability reporting, resource policy, and configuration. It must not depend on Android UI or TFN classes.
2. **Android graphics adapter** — owns EGL/Vulkan device and context lifecycle on the correct render thread, handles surface recreation, and exposes the graphics entry points required by the Minecraft runtime.
3. **TFN adapter** — packages and identifies the native libraries, maps user settings to NanoGL configuration, checks ABI/device compatibility, and provides a safe fallback to the user's existing renderer.

## Compatibility requirements before TFN can launch Minecraft with NanoGL

- Implement the runtime-facing OpenGL/EGL ABI or a documented supported bridge. A standalone EGL preview is not this ABI.
- Ensure context creation, current-context ownership, surface changes, swap/present, and teardown follow the runtime's thread model.
- Provide all required native dependencies for each packaged ABI.
- Report supported OpenGL/GLSL capabilities honestly; do not advertise unsupported extensions or versions.
- Preserve Minecraft framebuffer, texture, shader, synchronization, and readback semantics required by the supported game versions.
- Add a renderer self-test and explicit failure reason before allowing selection.
- Keep existing renderers available as fallback until device and game-version compatibility has been verified.

## Phased implementation

### Phase 1 — Contract and build boundary
- Document the exact runtime ABI and library-loading contract from TFN's game launch path.
- Define the NanoGL Android adapter API and native library naming/package layout.
- Add host-side tests for backend selection and configuration validation.

### Phase 2 — GLES adapter
- Implement an EGL/GLES adapter independent of the preview Activity.
- Add context ownership, surface lifecycle, and error reporting tests.
- Validate on physical Android devices before exposing it to the launcher.

### Phase 3 — Runtime compatibility
- Implement the required GL/EGL entry points or integrate a compatible translation layer.
- Validate representative Minecraft versions and rendering features.
- Compare output and stability against the existing TFN renderers.

### Phase 4 — TFN integration
- Add NanoGL to TFN's renderer registry only after the runtime ABI exists.
- Package matching native libraries and dependencies for supported ABIs.
- Add compatibility gating and automatic fallback.
- Build and test TFN APKs on physical devices.

## Current status

No TFN-launchable NanoGL native library exists yet. The preview APK only validates EGL/GLES drawing on its own surface. Do not label the renderer as Minecraft-compatible or promise Minecraft FPS until Phases 2–4 have been implemented and tested.
