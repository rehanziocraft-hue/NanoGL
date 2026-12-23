# NanoGL Plugin APK — Distribution Contract

Status: implementation specification; not yet a loadable Minecraft renderer.

## Goal

Ship NanoGL as a separately installable Android APK. A compatible launcher scans installed applications, reads renderer metadata, and loads the native renderer libraries from the plugin APK's native library directory.

## Confirmed TFN legacy plugin discovery contract

TFN's `NuxRendererPluginManager` recognizes an installed non-system APK when its Android application metadata contains:

- `fclPlugin=true` or `zalithRendererPlugin=true`
- a non-blank `renderer` string

The `renderer` value is colon-separated:

```
<renderer-id>:<GL-library-name>:<optional-EGL-library-name>
```

The parser also reads:

- `des`: renderer display name
- `pojavEnv`: colon-separated environment assignments
- `minMCVer` and `maxMCVer`: optional Minecraft version bounds

Within `pojavEnv`, TFN handles `POJAV_RENDERER` and `DLOPEN` specially. Other key/value pairs are passed as environment variables. Library names are resolved relative to the plugin APK's native library directory where applicable.

This is a TFN-specific compatibility observation from its current source, not a universal Android renderer-plugin standard. Other launchers may require different metadata or packaging.

## Intended NanoGL package metadata

The eventual NanoGL plugin APK may declare metadata in this shape, only after the runtime adapter is implemented and tested:

```xml
<meta-data android:name="fclPlugin" android:value="true" />
<meta-data android:name="renderer" android:value="opengles3:libnanogl_runtime.so:libnanogl_runtime.so" />
<meta-data android:name="des" android:value="NanoGL" />
<meta-data android:name="pojavEnv" android:value="POJAV_RENDERER=opengles3:DLOPEN=libnanogl_runtime.so" />
<meta-data android:name="minMCVer" android:value="1.17" />
```

Do not ship this metadata as a working renderer until the library exports the actual runtime ABI expected by the target Minecraft execution bridge. The example is a packaging target, not a working configuration.

## Native runtime requirements before enabling discovery

1. Identify and document the exact GL/EGL entry-point and context contract used by the target launcher runtime.
2. Implement the required ABI and EGL lifecycle; do not merely export JNI preview methods.
3. Package every required native dependency for each supported ABI.
4. Verify loading and symbol resolution in a test host before attempting Minecraft startup.
5. Test surface creation/recreation, context ownership, swap/present, GL state, resource lifetime, and error paths.
6. Add explicit Minecraft-version and device compatibility bounds based on tests.
7. Keep the launcher's existing renderer as the fallback until NanoGL passes real-game validation.

## Current limitations

The current Android app is a standalone EGL/GLES preview. Its `nanogl_android` shared library owns a preview surface/context and draws a demo scene. The core CMake target is a static library. Neither is presently a drop-in Minecraft GL/EGL runtime library.

Therefore the current preview APK must not be advertised as a Minecraft renderer plugin. No Minecraft compatibility, shader support, or in-game FPS claim is implied by this document.
