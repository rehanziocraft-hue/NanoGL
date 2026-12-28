# Standard GL entrypoint shim — ABI v1

This milestone introduces a conservative resolver for a small subset of standard OpenGL C entrypoint signatures. It is not a complete desktop OpenGL implementation and is not suitable for Minecraft/LWJGL startup yet.

## Implemented symbols

The resolver currently returns function pointers for:
- `glGetError`
- `glViewport`
- `glClearColor`
- `glClear`
- `glEnable` and `glDisable` (only BLEND, DEPTH_TEST, CULL_FACE)
- `glBlendFunc`
- `glScissor`
- `glGenBuffers`, `glDeleteBuffers`, `glBindBuffer`
- `glBufferData`, `glBufferSubData`
- `glActiveTexture`, `glGenTextures`, `glDeleteTextures`, `glBindTexture`
- `glTexParameteri`, `glTexImage2D`, `glTexSubImage2D`, `glGenerateMipmap`
- `glEnableVertexAttribArray`, `glDisableVertexAttribArray`, `glVertexAttribPointer`
- `glDrawArrays`, `glDrawElements`
- `glGenVertexArrays`, `glDeleteVertexArrays`, `glBindVertexArray`
- `glVertexAttribDivisor`, `glDrawArraysInstanced`, `glDrawElementsInstanced`
- `glGenFramebuffers`, `glDeleteFramebuffers`, `glBindFramebuffer`
- `glFramebufferTexture2D`, `glCheckFramebufferStatus`
- `glGenRenderbuffers`, `glDeleteRenderbuffers`, `glBindRenderbuffer`
- `glRenderbufferStorage`, `glFramebufferRenderbuffer`
- Shader lifecycle and diagnostics: `glCreateShader`, `glDeleteShader`, `glShaderSource`, `glCompileShader`, `glGetShaderiv`, `glGetShaderInfoLog`
- Program lifecycle and diagnostics: `glCreateProgram`, `glDeleteProgram`, `glAttachShader`, `glBindAttribLocation`, `glLinkProgram`, `glGetProgramiv`, `glGetProgramInfoLog`, `glUseProgram`
- Uniform lookup and setters: `glGetUniformLocation`, scalar/vector integer and float setters, and 2×2/3×3/4×4 matrix setters

Unsupported names return NULL. It does not alias GLES functions blindly. The wrappers call the thread-affine NanoGL desktop session bridge and maintain a small thread-local error latch for errors raised at the shim boundary.

## Deliberately not exposed yet

- Broader query/state coverage required by LWJGL, including extension enumeration, complete binding/state queries, and desktop version/capability reporting.
- Shader/program lifecycle and status-query entrypoints, VAO/framebuffer, synchronization, and broader draw entrypoints through standard GL signatures.
- Complete OpenGL error semantics, extension enumeration, desktop version/capability reporting, and context lifecycle integration.
- A complete LWJGL FunctionProvider or Minecraft renderer.

The existing `nanogl_lwjgl_bridge` remains a callback boundary around a registered desktop backend. This shim is not registered as that backend because it cannot truthfully advertise a desktop GL version or satisfy Minecraft's required function set.

## Build

Android CMake packages `libnanogl_gl_entrypoints.so` for supported ABIs. CI checks the library and its public resolver ABI. Passing that build check verifies packaging only, not OpenGL conformance or Minecraft compatibility.


### Conservative context queries

The shim exposes `glGetString` only for `GL_VENDOR` and `GL_RENDERER`, returning the actual GLES driver strings. It deliberately rejects `GL_VERSION` and `GL_EXTENSIONS` rather than misrepresenting an ES context as desktop OpenGL. `glGetIntegerv` currently supports a small allowlist of GLES-backed limits (`GL_MAX_TEXTURE_SIZE`, cube-map size, texture units, vertex attributes, renderbuffer size, and viewport dimensions). Unsupported pnames return `GL_INVALID_ENUM`; this is not a complete desktop query implementation.


The query shim also exposes `glGetFloatv` and `glGetBooleanv` for the same small allowlist of numeric limit pnames. These are conversions of the actual integer limit values, not general state queries. Boolean state queries such as `GL_BLEND` remain unsupported until NanoGL tracks and reports those states accurately.


Vertex input query coverage includes `glGetVertexAttribiv` for enabled, size, stride, type, and normalized state, and `glGetVertexAttribPointerv` for the attribute pointer. Buffer-binding identity and current generic attribute values are intentionally not exposed yet because NanoGL does not currently provide complete virtual-object/value semantics for those queries.


The current attribute-query subset includes `glGetVertexAttribiv` for `GL_VERTEX_ATTRIB_ARRAY_ENABLED`, `SIZE`, `STRIDE`, `TYPE`, and `NORMALIZED`, and `glGetVertexAttribPointerv` for `GL_VERTEX_ATTRIB_ARRAY_POINTER`. `GL_VERTEX_ATTRIB_ARRAY_BUFFER_BINDING` and `GL_CURRENT_VERTEX_ATTRIB` are not reported yet; returning native buffer names or fabricated current values would violate NanoGL's virtual-object boundary.

The resolver also exposes `glGetUniformfv` and `glGetUniformiv`. Both resolve NanoGL's virtual program and program-scoped uniform-location tokens before querying GLES, so native driver object names are not leaked through this path.


Float vertex-input queries expose `glGetVertexAttribfv` only for `GL_CURRENT_VERTEX_ATTRIB` (four float components). Other float query pnames remain unsupported until NanoGL can report their exact desktop semantics.


Buffer parameter query support now includes `glGetBufferParameteriv` for `GL_ARRAY_BUFFER` and `GL_ELEMENT_ARRAY_BUFFER`, with `GL_BUFFER_SIZE` and `GL_BUFFER_USAGE`. The query uses the currently bound NanoGL virtual buffer name and resolves it to the GLES object before forwarding.


Texture parameter query support now includes `glGetTexParameteriv` for the `GL_TEXTURE_2D` target and the `GL_TEXTURE_MIN_FILTER`, `GL_TEXTURE_MAG_FILTER`, `GL_TEXTURE_WRAP_S`, and `GL_TEXTURE_WRAP_T` pnames. Other targets and pnames remain explicitly unsupported.


The standard entrypoint shim currently exposes `glGetTexParameteriv` for 2D textures and the minification filter, magnification filter, and S/T wrap parameters only. Other texture targets and parameter names are not yet implemented.


Framebuffer and renderbuffer queries are exposed through `glGetFramebufferAttachmentParameteriv` and `glGetRenderbufferParameteriv`. The framebuffer query supports attachment object type, texture level/cube face, and component-size pnames; object-name lookup is intentionally not exposed yet. The renderbuffer query supports width, height, internal format, and component-size pnames.


The current query subset includes `glGetString` (vendor/renderer only), selected `glGetIntegerv`/`glGetFloatv`/`glGetBooleanv` capability and viewport/scissor queries, `glIsEnabled` for blend/depth/cull, and the typed buffer/texture/framebuffer/renderbuffer/vertex/uniform queries listed above. This is not complete OpenGL state-query coverage.
