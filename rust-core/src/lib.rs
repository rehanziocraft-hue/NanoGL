#![deny(unsafe_op_in_unsafe_fn)]

//! Dependency-free Rust policy and telemetry core shared with NanoGL's Android
//! native layer. Graphics API calls remain in the native GLES backend.

use std::sync::atomic::{AtomicU32, AtomicU64, Ordering};

const ABI_VERSION: u32 = 2;
const MIN_SCALE: f32 = 0.40;
const MAX_SCALE: f32 = 1.00;
const EWMA_SHIFT: u32 = 3; // 1/8 smoothing; cheap and stable on mobile CPUs.

static FRAME_COUNT: AtomicU64 = AtomicU64::new(0);
static FRAME_TIME_NS: AtomicU64 = AtomicU64::new(0);
static FRAME_TIME_EWMA_NS: AtomicU64 = AtomicU64::new(0);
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

/// Record a completed frame without locks or allocation. Zero durations are ignored.
#[no_mangle]
pub extern "C" fn nanogl_core_record_frame(frame_time_ns: u64) {
    if frame_time_ns == 0 {
        return;
    }

    FRAME_TIME_NS.store(frame_time_ns, Ordering::Relaxed);
    FRAME_COUNT.fetch_add(1, Ordering::Relaxed);

    // Lock-free exponentially weighted moving average (EWMA).
    let mut previous = FRAME_TIME_EWMA_NS.load(Ordering::Relaxed);
    loop {
        let next = if previous == 0 {
            frame_time_ns
        } else {
            previous - (previous >> EWMA_SHIFT)
                + (frame_time_ns >> EWMA_SHIFT)
        };
        match FRAME_TIME_EWMA_NS.compare_exchange_weak(
            previous,
            next,
            Ordering::Relaxed,
            Ordering::Relaxed,
        ) {
            Ok(_) => break,
            Err(actual) => previous = actual,
        }
    }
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
pub extern "C" fn nanogl_core_average_frame_time_ns() -> u64 {
    FRAME_TIME_EWMA_NS.load(Ordering::Relaxed)
}

#[no_mangle]
pub extern "C" fn nanogl_core_reset_telemetry() {
    FRAME_COUNT.store(0, Ordering::Relaxed);
    FRAME_TIME_NS.store(0, Ordering::Relaxed);
    FRAME_TIME_EWMA_NS.store(0, Ordering::Relaxed);
}

#[no_mangle]
pub extern "C" fn nanogl_core_target_frame_time_ns(target_fps: u32) -> u64 {
    if target_fps == 0 {
        return 0;
    }
    1_000_000_000u64 / u64::from(target_fps.clamp(1, 1000))
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn scale_is_clamped_and_non_finite_values_are_safe() {
        assert_eq!(nanogl_core_clamp_scale(0.1), MIN_SCALE);
        assert_eq!(nanogl_core_clamp_scale(1.5), MAX_SCALE);
        assert_eq!(nanogl_core_clamp_scale(f32::NAN), MAX_SCALE);
        assert_eq!(nanogl_core_clamp_scale(f32::INFINITY), MAX_SCALE);
    }

    #[test]
    fn scale_state_round_trips_safely() {
        assert_eq!(nanogl_core_set_scale(0.75), 0.75);
        assert_eq!(nanogl_core_get_scale(), 0.75);
    }

    #[test]
    fn frame_budget_handles_zero_and_caps_extremes() {
        assert_eq!(nanogl_core_target_frame_time_ns(0), 0);
        assert_eq!(nanogl_core_target_frame_time_ns(60), 16_666_666);
        assert_eq!(nanogl_core_target_frame_time_ns(10_000), 1_000_000);
    }

    #[test]
    fn telemetry_ignores_zero_and_tracks_frames() {
        nanogl_core_reset_telemetry();
        nanogl_core_record_frame(0);
        assert_eq!(nanogl_core_frame_count(), 0);
        nanogl_core_record_frame(10_000_000);
        nanogl_core_record_frame(20_000_000);
        assert_eq!(nanogl_core_frame_count(), 2);
        assert_eq!(nanogl_core_last_frame_time_ns(), 20_000_000);
        assert!(nanogl_core_average_frame_time_ns() > 10_000_000);
        nanogl_core_reset_telemetry();
        assert_eq!(nanogl_core_frame_count(), 0);
        assert_eq!(nanogl_core_average_frame_time_ns(), 0);
    }
}
