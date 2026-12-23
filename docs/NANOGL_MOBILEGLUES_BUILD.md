# NanoGL + MobileGlues Core Build

NanoGL uses **MobileGlues as its upstream rendering core**. NanoGL remains the product/integration layer: configuration, profiles, diagnostics, packaging, and launcher integration.

## Pinned upstream

- Repository: https://github.com/MobileGL-Dev/MobileGlues
- Revision: `e341beb88fea57e9e4153d36efa0ba1333f77dc0`
- License: GNU LGPL-2.1 (retain upstream notices and provide corresponding source when distributing covered binaries).
- Native library target: `mobileglues` (`libmobileglues.so`).
- Language standard: C++20 in the upstream CMake project.
- Android minimum API used by this build: 26.

The revision is pinned so that a future upstream change does not silently alter NanoGL's build.

## Android core build

GitHub Actions workflow: [Build MobileGlues Core for NanoGL](../.github/workflows/mobileglues-core-android.yml).

The workflow checks out the pinned upstream repository **with its submodules**, then builds separately for:

- `arm64-v8a`
- `armeabi-v7a`

Each ABI is uploaded as a separate artifact containing `libmobileglues.so`, the upstream license, ELF header verification, and build provenance.

## Important status boundary

A successful workflow proves that the pinned MobileGlues native core compiles for that ABI. It does **not** yet prove:

- NanoGL's C++ backend API calls MobileGlues.
- A Minecraft launcher can load it through its renderer/plugin ABI.
- Minecraft worlds, shaders, or modpacks run correctly.
- Performance or device compatibility on a physical phone.

The current standalone NanoGL preview remains a separate EGL/GLES smoke test. The next integration stage is a NanoGL adapter and a launcher-compatible packaging/metadata layer, followed by real Minecraft testing.

## Licensing

MobileGlues is LGPL-2.1. Keep its copyright/license notices, identify the exact upstream revision, and make the corresponding source and any modifications available under the applicable LGPL terms when distributing binaries. NanoGL's own license does not replace the upstream license.
