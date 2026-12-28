cmake_minimum_required(VERSION 3.22.1)
project(nanogl_mobilegl_control LANGUAGES CXX)
if(NOT ANDROID)
    message(FATAL_ERROR "NanoGL MobileGL control module is Android-only")
endif()
find_program(CARGO_NDK_EXECUTABLE cargo-ndk REQUIRED)
set(NANOGL_ROOT "${CMAKE_CURRENT_LIST_DIR}/../..")
set(NANOGL_MANIFEST "${NANOGL_ROOT}/rust-core/Cargo.toml")
set(NANOGL_TARGET_DIR "${CMAKE_CURRENT_BINARY_DIR}/rust-target")
execute_process(
    COMMAND "${CARGO_NDK_EXECUTABLE}" -t "${ANDROID_ABI}" --platform 26 --
            build --release --manifest-path "${NANOGL_MANIFEST}"
            --target-dir "${NANOGL_TARGET_DIR}"
    WORKING_DIRECTORY "${NANOGL_ROOT}/rust-core"
    RESULT_VARIABLE NANOGL_CARGO_RESULT
    OUTPUT_VARIABLE NANOGL_CARGO_OUTPUT
    ERROR_VARIABLE NANOGL_CARGO_ERROR
)
if(NOT NANOGL_CARGO_RESULT EQUAL 0)
    message(FATAL_ERROR "NanoGL Rust core build failed:\n${NANOGL_CARGO_OUTPUT}\n${NANOGL_CARGO_ERROR}")
endif()
if(ANDROID_ABI STREQUAL "arm64-v8a")
    set(NANOGL_RUST_TARGET "aarch64-linux-android")
elseif(ANDROID_ABI STREQUAL "armeabi-v7a")
    set(NANOGL_RUST_TARGET "armv7-linux-androideabi")
else()
    message(FATAL_ERROR "Unsupported NanoGL ABI: ${ANDROID_ABI}")
endif()
set(NANOGL_RUST_ARCHIVE "${NANOGL_TARGET_DIR}/${NANOGL_RUST_TARGET}/release/libnanogl_rust_core.a")
if(NOT EXISTS "${NANOGL_RUST_ARCHIVE}")
    message(FATAL_ERROR "NanoGL Rust archive missing: ${NANOGL_RUST_ARCHIVE}")
endif()
add_library(nanogl_rust_core STATIC IMPORTED GLOBAL)
set_target_properties(nanogl_rust_core PROPERTIES IMPORTED_LOCATION "${NANOGL_RUST_ARCHIVE}")
add_library(nanogl_control SHARED nanogl_control_jni.cpp)
target_compile_features(nanogl_control PRIVATE cxx_std_17)
target_include_directories(nanogl_control PRIVATE "${NANOGL_ROOT}/rust-core/include")
target_link_libraries(nanogl_control PRIVATE nanogl_rust_core android log dl m)
target_compile_options(nanogl_control PRIVATE -Wall -Wextra -Wpedantic)
set_target_properties(nanogl_control PROPERTIES OUTPUT_NAME "nanogl_control")
