# AmberLauncher renderer adapter contract

Status: **discovery verified; NanoGL runtime integration not implemented**.

This note records the public AmberLauncher contract inspected from its source. AmberLauncher is a NUX Launcher fork based on Zalith Launcher 2 and PojavLauncher. The contract below is specific to that family and must not be assumed to apply to unrelated launchers.

## Verified discovery path

Source inspected:
- `app/src/main/java/com/israadev/nuxlauncher/core/renderer/NuxRendererPluginManager.kt`
- `app/src/main/java/com/israadev/nuxlauncher/core/renderer/v2/NuxRendererV2Manager.kt`
- `app/src/main/java/com/israadev/nuxlauncher/core/renderer/v2/RendererV2Models.kt`

AmberLauncher scans installed non-system applications with `PackageManager.GET_META_DATA`. Renderer Plugin V2 is discovered through an integer resource reference in application metadata:

```xml
<meta-data
    android:name="fclPlugin_V2"
    android:resource="@string/nanogl_renderer_config" />
```

The referenced string resource contains JSON. The parser reads these fields:

- `displayName`: renderer label shown by the launcher.
- `rendererId`: renderer family ID; examples in the source default to `opengles3`.
- `rendererGLPath`: path to the graphics translation library.
- `rendererEGLPath`: path to the EGL library/bridge.
- `dlopenLibPaths`: optional array of additional native libraries to load.
- `env`: optional environment configuration array.
- `minMCVer`, `maxMCVer`: optional Minecraft version bounds.

A native path prefixed with `**|` is resolved relative to the plugin APK's `ApplicationInfo.nativeLibraryDir`. The launcher parses environment entries as normal, selectable, customizable, or toggleable settings.

The legacy discovery route is separate: `fclPlugin` or `zalithRendererPlugin` plus a non-empty `renderer` metadata string. Do not mix legacy and V2 formats without a reason.

## NanoGL packaging target (not yet shippable)

When the runtime is genuinely Minecraft-compatible, the separate plugin APK should:
1. Use its own package ID (not the launcher package).
2. Package matching `arm64-v8a` and `armeabi-v7a` native libraries under Android's native library directory.
3. Point `rendererGLPath` at the actual desktop-OpenGL-to-GLES compatibility implementation.
4. Point `rendererEGLPath` at an EGL implementation that satisfies the launcher's expected lifecycle.
5. List required dependencies in `dlopenLibPaths` in dependency-safe order.
6. Declare conservative Minecraft version bounds and only the environment settings actually implemented.
7. Be tested through the launcher's real game process before release.

Example JSON shape for a future plugin (illustrative only; paths are intentionally placeholders):

```json
{
  "displayName": "NanoGL Rust",
  "rendererId": "opengles3",
  "rendererGLPath": "**|libnanogl_gl.so",
  "rendererEGLPath": "**|libnanogl_egl.so",
  "dlopenLibPaths": ["**|libnanogl_runtime.so"],
  "env": [],
  "minMCVer": "VERSION_AFTER_VALIDATION",
  "maxMCVer": "VERSION_AFTER_VALIDATION"
}
```

## Important compatibility boundary

The current `libnanogl_runtime.so` only probes a host-owned EGL context and resolves GLES procedure addresses. It does **not** translate Minecraft/LWJGL desktop OpenGL calls into GLES, implement the full required GL/EGL ABI, or manage the launcher's surface lifecycle. Therefore it must not be advertised as `rendererGLPath` or registered as a playable renderer.

The discovery metadata is now known, but the runtime library and plugin APK remain blocked on a real Minecraft-compatible graphics backend.

## Source links

- AmberLauncher source: https://github.com/ItsVynzzzz/AmberLauncher
- Legacy plugin scanner: https://github.com/ItsVynzzzz/AmberLauncher/blob/main/app/src/main/java/com/israadev/nuxlauncher/core/renderer/NuxRendererPluginManager.kt
- V2 plugin scanner/parser: https://github.com/ItsVynzzzz/AmberLauncher/blob/main/app/src/main/java/com/israadev/nuxlauncher/core/renderer/v2/NuxRendererV2Manager.kt
- V2 config model: https://github.com/ItsVynzzzz/AmberLauncher/blob/main/app/src/main/java/com/israadev/nuxlauncher/core/renderer/v2/RendererV2Models.kt


## New NanoGL host-session bridge

The repository now contains `nanogl_launcher_adapter` ABI v1
(`include/nanogl/launcher_adapter.h`). It can attach to an EGL context that
the host has already made current, verify GLES 3.0+, load the dispatch table,
and create NanoGL's context-scoped frontend state. It enforces same-thread
session access and leaves EGL ownership with the launcher.

This is useful groundwork for an eventual AmberLauncher adapter, but it is
**not** the V2 renderer plugin itself. It does not provide desktop GL symbols
or a working `rendererGLPath`, so no `fclPlugin_V2` metadata is published.
The host-session ABI now validates EGL context identity and supports explicit\ncontext-loss notification and transactional rebind after a replacement context\nis current. This remains a GLES bridge, not the Minecraft renderer. The remaining\nlauncher-specific work is to implement the desktop GL ABI,
match the launcher's renderer initialization/shutdown callbacks, package a
separate plugin APK, and validate an actual Minecraft process.
