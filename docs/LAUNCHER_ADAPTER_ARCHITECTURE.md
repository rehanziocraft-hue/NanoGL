# NanoGL launcher adapter architecture

Status: design and discovery stage. This document does not claim Minecraft renderer compatibility.

## Goal

Make NanoGL integratable with multiple Android Minecraft launchers through small, independent adapters. There is no universal Android Minecraft renderer-plugin ABI, so each launcher adapter must target a verified host contract.

## Three components

### 1. Minecraft renderer interface

The renderer-facing layer must eventually expose the GL/EGL behavior expected by the Minecraft runtime: context lifecycle, GL entry points, resource semantics, synchronization, framebuffer behavior, and capability reporting. The current NanoGL preview API is not this interface. Do not register it as a working Minecraft renderer.

### 2. OpenGL/EGL runtime backend

The Android backend must own or correctly attach to the launcher's EGL context according to that runtime's contract. It must handle context currentness, surface create/recreate/destroy, presentation, thread ownership, error reporting, and all required GL symbols. A preview Activity creating its own EGL context is not sufficient.

### 3. Launcher adapters and registration

Keep launcher-specific discovery and packaging outside the NanoGL core. Each adapter must define:
- plugin discovery metadata and package layout;
- native library names and ABI variants;
- environment variables and launch arguments;
- Minecraft version/device compatibility gates;
- safe fallback to the launcher's existing renderer.

## Known and unknown host contracts

| Host | Current evidence | Status |
|---|---|---|
| TFN Launcher family | Existing project notes describe a NuxRendererPluginManager metadata convention (fclPlugin / zalithRendererPlugin, renderer, des, pojavEnv). | Metadata discovery is documented; runtime GL ABI is not implemented or verified. |
| AmberLauncher (NUX/Zalith family) | Public source confirms legacy metadata and Renderer Plugin V2 via `fclPlugin_V2` string-resource JSON. | Discovery contract verified; NanoGL graphics runtime and game launch remain unimplemented. See `AMBERLAUNCHER_ADAPTER.md`. |
| Other Android launchers | Contracts vary; no universal plugin standard is established. | Must be handled through individual adapters after discovery. |

The TFN metadata convention must not be copied blindly to unrelated launchers.

## Compatibility workflow

1. Identify a launcher and obtain its public source, plugin documentation, or a reproducible test host.
2. Record the exact discovery metadata, native loading behavior, ABI requirements, and runtime GL/EGL contract.
3. Implement or adapt the NanoGL runtime backend to that contract.
4. Add a launcher-specific adapter and package only the native libraries required by that launcher.
5. Run symbol-loading and lifecycle tests, then test supported Minecraft versions on physical devices.
6. Expose the renderer in that launcher only after the checks pass; preserve the previous renderer as fallback.

## Current repository boundary

The current Android app is an EGL/GLES preview. The public Renderer API has no registered platform backend, and the project does not yet export a drop-in Minecraft GL/EGL runtime. Therefore no launcher should display NanoGL as a working Minecraft renderer yet.

## Compatibility policy

Use explicit support states: planned, metadata-discovery-verified, native-load-verified, Minecraft-smoke-tested, and device-validated. Never use supported based only on successful APK compilation.