# NanoGL GLES dispatch table

This versioned table collects native OpenGL ES function pointers for the EGL
context already made current by a launcher. Load it on the context-owning
thread.

## ABI v7

ABI v4 added object lifecycle entrypoints for vertex arrays, framebuffers and
renderbuffers, including OES fallbacks for vertex-array generation, binding and
deletion. It retains shader/program diagnostics, buffer updates and deletion,
texture creation/deletion and parameters, vertex attributes, scalar/vector/matrix uniforms,
indexed drawing, and basic blend/scissor state functions.

The loader requires only a minimal query/clear path. Other functions are
optional at load time. A capability bit is set only when every function in its
group is available. Consumers must check both the capability bit and pointer
before calling a function. The caller must initialize `struct_size` to
`sizeof(NanoGLGLESDispatch)`. On failure, the caller's table remains unchanged.
ABI v5 added explicit texture sub-image, mipmap, and framebuffer dispatch groups with OES fallbacks. ABI v6 adds GLES3 instanced draw and vertex attribute divisor entrypoints plus an instanced-draw capability bit. ABI v7 expands the uniform dispatch group with float/int vector setters (2/3/4 components) and 2x2/3x3 matrix setters; matrix transpose is handled by the frontend because GLES requires `GL_FALSE`. Consumers must check the exact ABI version and structure size before using the table; ABI v7 is not binary-compatible with earlier layouts.

## Frontend object names

The GLES frontend exposes virtual object names for buffers, textures, shaders,
programs, VAOs, FBOs and RBOs. The new generation/deletion adapters register
native driver names in the context-owned registry and return virtual names to
the frontend. Bind adapters resolve those names before forwarding to GLES.
Zero remains the default object name. Invalid or stale nonzero names are
rejected. Context loss invalidates the registry.

Shader compilation through `nanogl_shader_compile_es300` remains a lower-level
native helper and returns a native shader handle; callers must not pass that
handle to virtual-name bind/attach APIs without registering it. Full shader
source translation, program attachment/link/uniform virtualization and all
OpenGL object semantics remain incomplete.

## Limitations

This is a native GLES dispatch table, not a desktop OpenGL implementation.
It does not provide desktop GL entry points, complete GL state emulation,
full GLSL desktop-to-ES translation, extension emulation, complete framebuffer
compatibility, or an LWJGL/Minecraft runtime contract. Successful loading does
not mean Minecraft can launch. Those remain separate compatibility-layer
milestones.


## Frontend ABI v2

The frontend C ABI is version 2. Uniform locations returned by the GLES frontend are context-owned opaque tokens scoped to their program. Uniform updates resolve tokens against the currently bound frontend program; stale tokens are invalidated when a program is relinked or deleted and when the EGL context is lost. Vertex attribute enable, pointer format, captured array-buffer name, offset, and divisor are recorded per VAO in the context state cache. These features do not constitute desktop OpenGL entrypoint interception.


ABI v10 adds `GetVertexAttribfv` to the dispatch table. NanoGL currently uses it only for the four-component `GL_CURRENT_VERTEX_ATTRIB` query; this does not imply complete desktop vertex attribute query coverage.


ABI v11 adds `GetTexParameteriv` for the limited desktop-session texture parameter query path. ABI v12 adds renderbuffer and framebuffer-attachment query dispatch functions.


ABI v11 adds `GetTexParameteriv` to the dispatch structure. Consumers must compare both `abi_version` and `struct_size`; ABI v11 changes the binary layout from v10.


ABI v12 adds `GetRenderbufferParameteriv` and `GetFramebufferAttachmentParameteriv` for the constrained desktop-session query wrappers. Consumers must validate both ABI version and structure size.


ABI v13 adds the `IsEnabled` dispatch entry used by the limited `glIsEnabled` query for blend, depth-test, and cull-face capabilities. The integer/float/boolean query wrappers also support the four-component `GL_VIEWPORT` and `GL_SCISSOR_BOX` values.
