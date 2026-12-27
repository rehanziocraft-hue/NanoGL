# Minecraft-ready completion gates

This checklist prevents a preview build or a successful native compile from
being mistaken for a Minecraft-compatible renderer.

## Five blocking workstreams

| Workstream | Current implementation | Still required |
|---|---|---|
| 1. Desktop OpenGL ABI | Portable backend-registration ABI v1, version/capability validation, backend-owned typed proc resolver, plus native GLES dispatch | Implement the actual desktop GL entrypoints/signatures LWJGL requests, desktop semantics, extension reporting and a tested proc-address implementation. The new ABI is only a registration boundary. |
| 2. GLSL translation | Conservative desktop version rewrite to GLSL ES 3.00, precision preamble, common legacy token rewrites (`attribute`/`varying`, `texture2D`/`textureCube`, fragment `gl_FragColor`), driver compile/link logs | A real parser/compiler pipeline for full desktop GLSL syntax, broader qualifiers/built-ins/extensions, macro and include handling, multiple fragment outputs, diagnostics, and representative shader-pack cases. Current legacy token rewriting is limited and rejects `gl_FragData`. Evaluate maintained translator dependencies and licenses before integrating. |
| 3. GL state and objects | Context-scoped object registry; per-VAO element-buffer and vertex-attribute enable/pointer/divisor capture; cache invalidation; same-thread enforcement; common buffers/textures/draw/FBO adapters; scalar/vector/matrix uniform forwarding; seven-entry core GL error queue | Full state replay/fallback when native VAOs are unavailable; broader texture targets/formats; framebuffer blit/readback; sync/query; complete GL error propagation through every wrapper; complete deletion/reference rules; context recreation and multi-context validation. |
| 4. Launcher adapter | Adapter-neutral host EGL session ABI v2 with EGL identity validation, context-loss notification and transactional rebind; AmberLauncher V2 discovery contract documented | A real desktop-GL renderer library, verified AmberLauncher V2 renderer callbacks/lifecycle integration and plugin APK; separate verified adapters for other launchers. Do not point `rendererGLPath` at the GLES session bridge. |
| 5. Minecraft runtime validation | Rust/native CI and Android ARM32/ARM64 packaging checks | Load through the actual launcher process, initialize LWJGL, reach title screen, enter/leave a world, render continuously, handle resize/context loss, and validate the target Minecraft/mod/shader combinations on real devices. |

## Current additional foundation (not a release gate)

- GLES dispatch ABI v7 adds scalar and 2/3/4-component float/integer uniform setters plus 2x2/3x3/4x4 matrix setters. The frontend resolves program-scoped uniform tokens and transposes matrix arrays on the CPU when desktop semantics request transpose. Android ABI v7 compilation is being checked in CI.

- Desktop GL ABI v1 is implemented and unit-tested for backend registration, version validation, capability retrieval, safe symbol-name handling, and resolver exception containment.
- GL state now caches element-array-buffer bindings independently per VAO and records per-VAO vertex-attribute enable, pointer format/buffer/offset, and divisor state. The GLES frontend updates this cache when those operations are called; complete state replay and fallback emulation are still outstanding.
- The frontend error queue recognizes all seven core GL error enums and preserves first-occurrence FIFO behavior.
- The ABI is packaged as `libnanogl_desktop_gl_abi.so` for Android ARM32/ARM64 and checked by CI.
- This does not provide desktop GL functions or permit a Minecraft renderer registration.

## Release acceptance checklist

- [ ] Desktop GL ABI version and every required LWJGL symbol verified against the exact Minecraft/LWJGL build.
- [ ] Unsupported GL calls/features fail safely and are never advertised as supported.
- [ ] GLSL translation tests cover representative vanilla, Sodium, and shader-pack sources.
- [ ] State/object tests cover context recreation, multiple contexts, VAO capture, framebuffer attachments, and deletion.
- [ ] Android ARM32 and ARM64 libraries build and their exported ABI symbols are verified.
- [ ] AmberLauncher plugin metadata points only to a completed desktop GL implementation and follows its actual lifecycle.
- [ ] Vanilla Minecraft reaches the main menu and a playable world through NanoGL.
- [ ] Runtime logs, GL version/extensions, and frame diagnostics are captured from the actual Minecraft process.
- [ ] Other launchers are tested through their own adapters; no cross-launcher contract is assumed.

**Current release status: NOT MINECRAFT-READY.** The host EGL session adapter
is an integration foundation, not a renderer plugin. The Android preview APK
is not a Minecraft test build.
