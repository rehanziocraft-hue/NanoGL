# AmberLauncher renderer adapter contract

Status: **plugin discovery verified; NanoGL runtime integration not implemented**.

This note records the public AmberLauncher contract inspected from its source. AmberLauncher is a NUX Launcher fork based on Zalith Launcher 2 and PojavLauncher. This contract is specific to that launcher family and must not be assumed to apply to unrelated launchers.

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

The referenced string resource contains JSON. The parser reads:
- `displayName`
- `rendererId`
- `rendererGLPath`
- `rendererEGLPath`
- `dlopenLibPaths`
- `env`
- `minMCVer`, `maxMCVer`

Native paths prefixed with `**|` are resolved relative to the plugin APK's `ApplicationInfo.nativeLibraryDir`. The legacy discovery route is separate: `fclPlugin` or `zalithRendererPlugin` plus a non-empty `renderer` metadata string.

## NanoGL host-session bridge (implemented foundation)

The repository contains `nanogl_launcher_adapter` ABI v2 (`include/nanogl/launcher_adapter.h`). It:
- attaches to an EGL context already made current by the host;
- checks GLES 3.0+ and loads NanoGL's current GLES dispatch table;
- creates a context-scoped NanoGL frontend;
- enforces same-thread access and validates the captured EGL display, context, and draw surface;
- supports explicit context-loss notification and transactional rebind to a replacement current context;
- leaves creation, switching, unbinding, and destruction of host EGL objects to the launcher.

The Android ARM32/ARM64 CI build for adapter ABI v2 completed successfully in workflow run [#145](https://github.com/rehanziocraft-hue/NanoGL/actions/runs/51972110830). This confirms compilation and packaging of the current native libraries, not Minecraft runtime compatibility.

## Why this is not yet a renderer plugin

The bridge exposes a host-owned GLES context and GLES procedure resolver. It does **not** implement desktop OpenGL entrypoints or semantics expected by Minecraft/LWJGL, full desktop GLSL translation, or the launcher's complete renderer lifecycle. Therefore:
- do not point `rendererGLPath` at `libnanogl_runtime.so` or `libnanogl_launcher_adapter.so`;
- do not publish `fclPlugin_V2` metadata yet;
- do not describe the current APK as Minecraft-ready.

## Remaining AmberLauncher-specific work

When the desktop-GL compatibility backend is implemented, the separate plugin APK must:
1. use its own package ID;
2. package matching `arm64-v8a` and `armeabi-v7a` native libraries;
3. point `rendererGLPath` at the actual desktop-OpenGL-to-GLES implementation;
4. point `rendererEGLPath` at an EGL implementation that satisfies the launcher's expected lifecycle;
5. list required dependencies in dependency-safe order;
6. declare only validated Minecraft version bounds and implemented environment settings;
7. integrate the launcher's verified initialization/shutdown callbacks and be tested through its real game process.

A future configuration may resemble the following, but its paths are placeholders and must not be shipped before the backend exists:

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

## Source links

- [AmberLauncher repository](https://github.com/ItsVynzzzz/AmberLauncher)
- [Legacy plugin scanner](https://github.com/ItsVynzzzz/AmberLauncher/blob/main/app/src/main/java/com/israadev/nuxlauncher/core/renderer/NuxRendererPluginManager.kt)
- [V2 plugin scanner/parser](https://github.com/ItsVynzzzz/AmberLauncher/blob/main/app/src/main/java/com/israadev/nuxlauncher/core/renderer/v2/NuxRendererV2Manager.kt)
- [V2 config model](https://github.com/ItsVynzzzz/AmberLauncher/blob/main/app/src/main/java/com/israadev/nuxlauncher/core/renderer/v2/RendererV2Models.kt)
