# NanoGL Architecture Decision: MobileGlues Base

Status: Accepted as the development base for the next NanoGL phase.

Date: 2026-12-23

## Decision

NanoGL will evaluate and develop from the upstream MobileGlues renderer core rather than reimplementing a Minecraft Java graphics compatibility layer from scratch.

- Upstream renderer core: https://github.com/MobileGL-Dev/MobileGlues
- Upstream release/project documentation: https://github.com/MobileGL-Dev/MobileGlues-release
- License: GNU LGPL-2.1, as stated by the upstream core and release project.

This decision does not mean NanoGL is already a working Minecraft renderer or that an upstream fork has already been created.

## Why this base

Upstream documentation describes MobileGlues as a desktop OpenGL implementation running over host OpenGL ES 3.x, with GLES 3.2 preferred and GLES 3.0 as its stated minimum. Its documented goals include Minecraft Java Edition, Sodium, and many shaderpacks through Iris or OptiFine. Actual compatibility depends on the Minecraft version, mods, driver, device, and shaderpack.

## License and attribution requirements

Before redistributing a modified build, NanoGL must:
- Include the LGPL-2.1 license text and preserve applicable copyright and attribution notices.
- Clearly identify NanoGL changes and avoid presenting modified code as an official MobileGlues release.
- Provide the corresponding source code for the covered LGPL components and the modifications to those components under the applicable LGPL terms.
- Keep third-party component notices and licenses intact; audit each dependency and asset separately.
- Review the LGPL-2.1 requirements for the exact binary packaging and linking method used by the Android plugin.

This document is an engineering checklist, not legal advice.

## NanoGL work plan

1. Pin and inspect a specific upstream MobileGlues commit and its submodules.
2. Create a clean NanoGL integration branch/fork while retaining upstream history and notices.
3. Build the unmodified upstream core for Android first; record ABI, NDK, CMake, and dependency requirements.
4. Verify the runtime-facing OpenGL/EGL symbols and lifecycle expected by TFN before registering NanoGL in the launcher.
5. Add NanoGL-owned branding, settings, diagnostics, and performance profiles without breaking upstream behavior.
6. Run compatibility tests on multiple devices. The Vivo 1807 / Adreno 505 is a required test target, not a guaranteed supported device.
7. Publish source, notices, build instructions, and test results with every distributable build.

## Acceptance gates

- No claim of Minecraft compatibility based only on the standalone preview FPS.
- No TFN renderer entry until the native runtime adapter is loadable and passes a Minecraft launch test.
- No performance claims without repeatable in-game measurements.
- Keep an upstream attribution and changelog trail for all inherited and modified code.

## Current status

Selected as the base: yes.
Actual upstream fork created: no.
MobileGlues native core integrated into NanoGL: no.
Minecraft runtime compatibility verified: no.
TFN Launcher integration verified: no.
