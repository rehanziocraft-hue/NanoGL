# NanoGL Minecraft Runtime Preview

This preview APK is a TFN-compatible renderer plugin package using the pinned upstream MobileGlues plugin/core as its rendering implementation.

## What this build is for

- Install the APK alongside TFN Launcher.
- Select **NanoGL Renderer Preview (MobileGlues core)** in TFN's renderer selection.
- Test Minecraft 1.21.1 launch, world loading, and basic rendering.
- Report startup failures and logs before attempting shaders.

## Important scope

This is an integration smoke-test package, not a completed independent NanoGL graphics backend. The rendering implementation is upstream MobileGlues. NanoGL's Rust Core, render-scale pipeline, and telemetry are not yet connected to Minecraft's live frame loop. Do not treat the APK's success as proof that those NanoGL-owned parts are integrated.

The APK is built from MobileGlues-plugin commit `ed768fb3630ce01b37d0b6f52902a9c05fe64496`, with its recursive submodules, and changes only the Android application ID and visible plugin label. Upstream renderer metadata and native library names are retained so TFN can load the renderer through its existing plugin contract.

## Device notes

The upstream Android plugin has a minimum API level of 26. The user's Vivo 1807 on Android 8.1 meets that API-level floor, but GPU/driver compatibility and available RAM still require a real-device test. Start with no shaders and conservative video settings.

## Licensing

The renderer core is GNU LGPL-2.1-only; plugin and bundled third-party components retain their respective upstream licenses. Preserve the upstream notices when redistributing.
