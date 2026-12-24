# NanoGL Rust Core

This crate is the first native Rust runtime component of NanoGL. It is intentionally
small and dependency-free so it can be cross-compiled for Android ARMv7 and ARM64.

The C ABI currently provides:
- ABI version handshake
- safe render-scale clamping and shared scale state
- frame-time telemetry
- target frame-budget calculation

OpenGL ES/EGL calls remain in the C++ Android backend. This is an incremental
Rust/C++ boundary, not a claim that the Minecraft renderer or shader pipeline is
already implemented.
