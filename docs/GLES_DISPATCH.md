# NanoGL GLES dispatch table

This versioned table collects native OpenGL ES function pointers for the EGL
context already made current by a launcher. Load it on the context-owning
thread.

## ABI v2

ABI v2 adds shader/program diagnostics, buffer updates and deletion, texture
creation/deletion and parameters, vertex attributes, common uniforms, indexed
drawing, and basic blend/scissor state functions.

The loader requires only a minimal query/clear path. Other functions are
optional at load time. A capability bit is set only when every function in its
group is available. Consumers must check both the capability bit and pointer
before calling a function. The caller must initialize struct_size to
sizeof(NanoGLGLESDispatch). On failure, the caller's table remains unchanged.

## Limitations

This is a native GLES dispatch table, not a desktop OpenGL implementation.
It does not provide desktop GL entry points, GL state emulation, GLSL desktop
to ES translation, extension emulation, framebuffer compatibility, or an
LWJGL/Minecraft runtime contract. Successful loading does not mean Minecraft
can launch. Those remain separate compatibility-layer milestones.
