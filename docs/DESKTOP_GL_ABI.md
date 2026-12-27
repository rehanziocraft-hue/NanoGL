# Desktop OpenGL ABI boundary

Status: **ABI registration foundation only; no Minecraft-compatible GL backend yet.**

## ABI v1

`include/nanogl/desktop_gl_abi.h` defines a portable C boundary for registering a future desktop-GL backend. It provides:
- versioned backend and capability structures;
- explicit desktop GL major/minor capability reporting;
- a backend-owned procedure resolver;
- strict structure-size and ABI-version checks;
- conservative desktop GL version-range validation;
- bounded procedure-name validation (maximum 255 bytes), including null/empty/whitespace rejection;
- explicit feature-mask checks that never infer features from the GLES version;
- capability retrieval without advertising unimplemented features.

The implementation and unit tests are platform-independent and are built by the root CMake project.

## Critical semantic boundary

This ABI is deliberately not a GL translator and does not make the GLES dispatch table look like desktop OpenGL. It does not:
- implement LWJGL-required desktop GL entrypoints;
- convert desktop GL state, object, synchronization, query, framebuffer, or texture semantics;
- translate desktop GLSL into GLSL ES;
- enumerate extensions or expose a truthful desktop GL extension string;
- provide EGL lifecycle integration or a Minecraft launcher plugin.

The resolver must be supplied by a future backend that actually implements each returned function. A resolver must never return a GLES function merely because the symbol names match. The reported version and feature bits must describe tested desktop semantics, not the underlying GLES version.

## Acceptance tests still required

Before connecting this ABI to LWJGL:
1. compare exported entrypoints against the exact LWJGL native requirements for the target Minecraft version;
2. implement and test every advertised function and its error/state semantics;
3. validate object identity, context loss, VAO state, FBO operations, sync/query and readback;
4. translate representative vanilla, Sodium and shader-pack GLSL;
5. test the exact launcher load order and lifecycle;
6. run vanilla Minecraft through title screen and a world on real ARM32/ARM64 devices.

A successful ABI unit test validates registration and bounds checking only. It does not validate OpenGL compatibility or Minecraft readiness.
