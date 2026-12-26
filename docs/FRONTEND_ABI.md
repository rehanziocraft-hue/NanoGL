# NanoGL frontend ABI v1

`nanogl_frontend` exports a C ABI for one host-owned graphics context.
It manages cached context state and virtual object names; it does not intercept
desktop OpenGL calls.

The host owns EGL, current contexts, surfaces, and swap. Create one NanoGL
context object per host GL context and call state setters only on the render
thread. On context loss call `nanogl_context_on_context_lost` to invalidate
state and object names. Frontend names remain monotonic across context loss so
stale names cannot alias newly registered objects.

State setters return 1 when changed, 0 when unchanged, and -1 for invalid
arguments. They update cache only and do not issue GLES calls. Object
registration maps frontend names to backend GLES names scoped by object kind.

This ABI is not a complete desktop OpenGL implementation. GL entrypoint
interception, shader translation, VAO/framebuffer emulation, desktop GL feature
coverage, LWJGL integration, and launcher registration remain pending.
