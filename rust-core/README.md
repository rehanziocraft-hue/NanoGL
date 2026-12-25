# NanoGL Rust Core

Dependency-free Rust policy and telemetry library cross-compiled for Android ARMv7
and ARM64. The C ABI is intentionally small and keeps graphics API calls in the
native backend.

## Runtime API

- ABI version 2 handshake.
- Finite, bounded render-scale state (40%–100%).
- Lock-free frame counter and last-frame duration.
- Exponentially weighted moving average (EWMA) for frame-time telemetry.
- Telemetry reset and target frame-budget calculation.
- Zero-duration samples are ignored; no allocation or mutex is used in the
  per-frame recording path.

The telemetry is diagnostic, not a promise of higher FPS. Render-scale state
must be connected to the game's real framebuffer before it can change Minecraft
rendering quality or performance. The current integration records frame timing
from the EGL present path; it does not yet implement adaptive scaling or a
separate NanoGL GL/EGL translation backend.

Run native unit tests with:

    cargo test --manifest-path rust-core/Cargo.toml

Android builds target `aarch64-linux-android` and
`armv7-linux-androideabi`.
