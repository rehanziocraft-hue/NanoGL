# Minecraft-ready completion gates

This checklist prevents a preview build or a successful native compile from
being mistaken for a Minecraft-compatible renderer.

## Five blocking workstreams

| Workstream | Current implementation | Still required |
|---|---|---|
| 1. Desktop OpenGL ABI | Versioned native GLES dispatch and a small virtualized GLES frontend | Export the desktop GL entrypoints/signatures LWJGL actually requests; implement desktop semantics and correct proc-address behavior; report only implemented GL versions/extensions. |
| 2. GLSL translation | Conservative desktop version rewrite to GLSL ES 3.00, precision preamble, driver compile/link logs | A real parser/compiler pipeline for desktop GLSL syntax, qualifiers, built-ins, extensions, precision, diagnostics, and shader-pack cases. Evaluate maintained translator dependencies and licenses before integrating. |
| 3. GL state and objects | Context-scoped object registry, cache invalidation, same-thread enforcement, common buffers/textures/draw/FBO adapters, bounded per-context GL error queue | Full state virtualization, VAO attribute/divisor capture and fallback, texture targets and formats, framebuffer/blit/readback, sync/query, full GL error propagation through every wrapper, deletion rules, and context recreation. |
| 4. Launcher adapter | Adapter-neutral host EGL session ABI v2 with EGL identity validation, context-loss notification and transactional rebind; AmberLauncher V2 discovery contract documented | A real desktop-GL renderer library, verified AmberLauncher V2 renderer callbacks/lifecycle integration and plugin APK; separate verified adapters for other launchers. Do not point `rendererGLPath` at the GLES session bridge. |
| 5. Minecraft runtime validation | Rust/native CI and Android ARM32/ARM64 packaging checks | Load through the actual launcher process, initialize LWJGL, reach title screen, enter/leave a world, render continuously, handle resize/context loss, and validate the target Minecraft/mod/shader combinations on real devices. |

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
