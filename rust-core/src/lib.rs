#![deny(unsafe_op_in_unsafe_fn)]

//! Small, dependency-free Rust runtime core shared with NanoGL's Android JNI layer.
//! Graphics API calls remain in the native GLES backend; this crate owns safe,
//! deterministic renderer policy and frame telemetry.

use std::sync::atomic::{AtomicU32, AtomicU64, Ordering};

const ABI_VERSION: u32 = 1;
const MIN_SCALE: f32 = 0.40;
const MAX_SCALE: f32 = 1.00;

static FRAME_COUNT: AtomicU64 = AtomicU64::new(0);
static FRAME_TIME_NS: AtomicU64 = AtomicU64::new(0);
static RENDER_SCALE_BITS: AtomicU32 = AtomicU32::new(1.0f32.to_bits());

#[no_mangle]
pub extern "C" fn nanogl_core_abi_version() -> u32 {
    ABI_VERSION
}

#[no_mangle]
pub extern "C" fn nanogl_core_clamp_scale(scale: f32) -> f32 {
    if !scale.is_finite() {
        return 1.0;
    }
    scale.clamp(MIN_SCALE, MAX_SCALE)
}

#[no_mangle]
pub extern "C" fn nanogl_core_set_scale(scale: f32) -> f32 {
    let safe = nanogl_core_clamp_scale(scale);
    RENDER_SCALE_BITS.store(safe.to_bits(), Ordering::Relaxed);
    safe
}

#[no_mangle]
pub extern "C" fn nanogl_core_get_scale() -> f32 {
    f32::from_bits(RENDER_SCALE_BITS.load(Ordering::Relaxed))
}

#[no_mangle]
pub extern "C" fn nanogl_core_record_frame(frame_time_ns: u64) {
    FRAME_TIME_NS.store(frame_time_ns, Ordering::Relaxed);
    FRAME_COUNT.fetch_add(1, Ordering::Relaxed);
}

#[no_mangle]
pub extern "C" fn nanogl_core_frame_count() -> u64 {
    FRAME_COUNT.load(Ordering::Relaxed)
}

#[no_mangle]
pub extern "C" fn nanogl_core_last_frame_time_ns() -> u64 {
    FRAME_TIME_NS.load(Ordering::Relaxed)
}

#[no_mangle]
pub extern "C" fn nanogl_core_target_frame_time_ns(target_fps: u32) -> u64 {
    if target_fps == 0 { return 0; }
    1_000_000_000u64 / u64::from(target_fps.clamp(1, 1000))
}
