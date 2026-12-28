# MobileGL + NanoGL Android plugin build

## Latest verified build

- Workflow: [MobileGL Android plugin APK](https://github.com/rehanziocraft-hue/NanoGL/actions/runs/52328657326)
- Run ID: `52328657326` (Build #25)
- Result: all build and verification steps passed.
- Artifact: [MobileGL-renderer-plugin-arm64](https://github.com/rehanziocraft-hue/NanoGL/actions/runs/52328657326/artifacts/18064162645)
- Artifact ID: `18064162645`
- Archive size: `9,047,777` bytes
- Archive SHA-256: `67ffd43470572a369341e33b9fe9e96ebcb98e4271fcbf11211c0b926037ae9c`
- Expiration: 2027-01-11 15:54:47 UTC
- ABI: `arm64-v8a`
- Plugin metadata: FCL Renderer Plugin V2
- Android minimum SDK verified by APK metadata: API 26
- APK includes `lib/arm64-v8a/libMobileGL.so` and `lib/arm64-v8a/libnanogl_control.so`.
- Native architecture and NanoGL JNI entrypoint checks passed.
- The MobileGL ELF audit checks unresolved GL/EGL imports and requires direct GLES/EGL dependencies only when unresolved imports of the corresponding API family exist. This avoids incorrectly requiring direct `DT_NEEDED` entries when the backend resolves APIs dynamically.

## Build contents and current behavior

This is one combined FCL V2 plugin APK built from the pinned MobileGL upstream source and NanoGL's Rust policy/control module. MobileGL remains the only owner of the renderer's GL/EGL implementation and context lifecycle. NanoGL's control screen reads and changes its Rust policy state.

**Important:** the current NanoGL controls are not yet connected to MobileGL's live renderer or Minecraft frame callbacks. The successful build proves reproducible compilation, packaging, and the listed static checks; it does not prove launcher runtime compatibility, device driver compatibility, or Minecraft gameplay.

## Signing

The release APK is unsigned. It must be signed with the owner's own Android keystore before Android installation. Do not publish signing passwords or private keystore files in the repository or CI logs.

## Remaining work before Minecraft-ready

1. Identify and verify a stable MobileGL runtime control/telemetry interface from the pinned upstream source.
2. Connect NanoGL's adaptive render-scale policy to live renderer/frame telemetry without creating a second EGL context or competing GL implementation.
3. Verify plugin discovery and native-library loading in a supported launcher; implement a separate adapter for any launcher whose contract differs.
4. Validate startup, world rendering, resource reload, shader paths, orientation/resize, context loss, and shutdown in the actual Minecraft Java runtime.
5. Test on representative Android GPU/driver combinations, including Adreno 505, before declaring device support.

No preview build should be treated as a Minecraft test build.
