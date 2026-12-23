# Testing plan

## Android preview smoke test

Build and install the APK from android/. A successful run shows READY, the actual GL_RENDERER and GL_VERSION strings, a triangle preview, and approximate FPS. Save the GPU/driver text and Android version with bug reports.

## Device matrix

Test at minimum on Adreno and Mali devices, both arm64-v8a and armeabi-v7a where available. Record Android version, GPU renderer string, GLES version, display resolution, sustained FPS, crashes, and thermal throttling.

## Minecraft integration gate

Do not register the preview library as a Minecraft renderer. Before launcher integration, NanoGL must implement the renderer ABI/graphics translation layer expected by the selected Minecraft runtime, provide every required native dependency for each ABI, pass loader/context lifecycle tests, and be validated against named Minecraft versions and mod loaders. A launcher plugin manifest alone is not enough.
