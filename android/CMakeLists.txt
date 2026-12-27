cmake_minimum_required(VERSION 3.22.1)
project(NanoGLAndroid LANGUAGES CXX)

find_program(CARGO_EXECUTABLE cargo)
if(NOT CARGO_EXECUTABLE)
    message(FATAL_ERROR "Cargo is required. Install Rust and cargo-ndk.")
endif()

if(ANDROID_ABI STREQUAL "arm64-v8a")
    set(NANOGL_RUST_TARGET "aarch64-linux-android")
elseif(ANDROID_ABI STREQUAL "armeabi-v7a")
    set(NANOGL_RUST_TARGET "armv7-linux-androideabi")
else()
    message(FATAL_ERROR "NanoGL Rust core does not support ABI: ${ANDROID_ABI}")
endif()

set(NANOGL_RUST_MANIFEST "${CMAKE_CURRENT_LIST_DIR}/../rust-core/Cargo.toml")
set(NANOGL_RUST_TARGET_DIR "${CMAKE_BINARY_DIR}/rust-target")
execute_process(
    COMMAND "${CARGO_EXECUTABLE}" ndk -t "${ANDROID_ABI}" --platform 26 --
            build --release --manifest-path "${NANOGL_RUST_MANIFEST}"
            --target-dir "${NANOGL_RUST_TARGET_DIR}"
    RESULT_VARIABLE NANOGL_RUST_RESULT
    OUTPUT_VARIABLE NANOGL_RUST_OUTPUT
    ERROR_VARIABLE NANOGL_RUST_ERROR
    WORKING_DIRECTORY "${CMAKE_CURRENT_LIST_DIR}/../rust-core"
)
if(NOT NANOGL_RUST_RESULT EQUAL 0)
    message(FATAL_ERROR "NanoGL Rust core build failed:\n${NANOGL_RUST_OUTPUT}\n${NANOGL_RUST_ERROR}")
endif()

set(NANOGL_RUST_ARCHIVE "${NANOGL_RUST_TARGET_DIR}/${NANOGL_RUST_TARGET}/release/libnanogl_rust_core.a")
if(NOT EXISTS "${NANOGL_RUST_ARCHIVE}")
    message(FATAL_ERROR "Rust static library not found: ${NANOGL_RUST_ARCHIVE}")
endif()

add_library(nanogl_rust_core STATIC IMPORTED GLOBAL)
set_target_properties(nanogl_rust_core PROPERTIES IMPORTED_LOCATION "${NANOGL_RUST_ARCHIVE}")

add_library(nanogl_android SHARED app/src/main/cpp/nanogl_egl.cpp)
target_compile_features(nanogl_android PRIVATE cxx_std_17)
target_include_directories(nanogl_android PRIVATE "${CMAKE_CURRENT_LIST_DIR}/../rust-core/include")
target_link_libraries(nanogl_android PRIVATE nanogl_rust_core EGL GLESv3 android log)
target_compile_options(nanogl_android PRIVATE -Wall -Wextra -Wpedantic)

# Host-context bridge and GLES symbol resolver. The host retains EGL ownership.
add_library(nanogl_runtime SHARED app/src/main/cpp/nanogl_runtime.cpp)
target_compile_features(nanogl_runtime PRIVATE cxx_std_17)
target_include_directories(nanogl_runtime PUBLIC "${CMAKE_CURRENT_LIST_DIR}/../include")
target_link_libraries(nanogl_runtime PRIVATE EGL GLESv3 android log dl)
target_compile_options(nanogl_runtime PRIVATE -Wall -Wextra -Wpedantic)

# Versioned native GLES function table (dispatch ABI v7) for compatibility-layer consumers.
add_library(nanogl_gles_dispatch SHARED app/src/main/cpp/nanogl_gles_dispatch.cpp)
target_compile_features(nanogl_gles_dispatch PRIVATE cxx_std_17)
target_include_directories(nanogl_gles_dispatch PUBLIC "${CMAKE_CURRENT_LIST_DIR}/../include")
target_link_libraries(nanogl_gles_dispatch PRIVATE nanogl_runtime EGL GLESv3)
target_compile_options(nanogl_gles_dispatch PRIVATE -Wall -Wextra -Wpedantic)

# Conservative GLSL ES 3.00 preamble adapter; not a full desktop GLSL translator.
add_library(nanogl_shader_compat SHARED ../src/shader_compat.cpp app/src/main/cpp/nanogl_shader_compile.cpp)
target_compile_features(nanogl_shader_compat PRIVATE cxx_std_17)
target_include_directories(nanogl_shader_compat PUBLIC "${CMAKE_CURRENT_LIST_DIR}/../include")
target_compile_options(nanogl_shader_compat PRIVATE -Wall -Wextra -Wpedantic)


# Context-scoped frontend state and virtual object-name ABI. This library is
# packaged for launchers but does not yet intercept desktop OpenGL entrypoints.
add_library(nanogl_frontend SHARED
    ../src/gl_state.cpp
    ../src/object_registry.cpp
    ../src/frontend_abi.cpp
    app/src/main/cpp/nanogl_gles_frontend.cpp
    app/src/main/cpp/nanogl_gles_program.cpp
    app/src/main/cpp/nanogl_gles_resources.cpp
    app/src/main/cpp/nanogl_gles_draw_fbo.cpp
    ../src/shader_compat.cpp
)
target_compile_features(nanogl_frontend PRIVATE cxx_std_17)
target_include_directories(nanogl_frontend PUBLIC "${CMAKE_CURRENT_LIST_DIR}/../include")
target_link_libraries(nanogl_frontend PRIVATE GLESv3)
target_compile_options(nanogl_frontend PRIVATE -Wall -Wextra -Wpedantic)

# Portable desktop-GL backend registration ABI. This is an interface foundation, not a GL translator.
add_library(nanogl_desktop_gl_abi SHARED ../src/desktop_gl_abi.cpp ../src/typed_desktop_gl_dispatch.cpp)
target_compile_features(nanogl_desktop_gl_abi PRIVATE cxx_std_17)
target_include_directories(nanogl_desktop_gl_abi PUBLIC "${CMAKE_CURRENT_LIST_DIR}/../include")
target_compile_options(nanogl_desktop_gl_abi PRIVATE -Wall -Wextra -Wpedantic)

# Adapter-neutral session bridge for launchers that already own a current EGL context.
add_library(nanogl_launcher_adapter SHARED app/src/main/cpp/nanogl_launcher_adapter.cpp)
target_compile_features(nanogl_launcher_adapter PRIVATE cxx_std_17)
target_include_directories(nanogl_launcher_adapter PUBLIC "${CMAKE_CURRENT_LIST_DIR}/../include")
target_link_libraries(nanogl_launcher_adapter PRIVATE nanogl_runtime nanogl_gles_dispatch nanogl_frontend EGL)
target_compile_options(nanogl_launcher_adapter PRIVATE -Wall -Wextra -Wpedantic)


# Thread-local desktop-facing session wrappers. EGL remains host-owned.
add_library(nanogl_desktop_session SHARED app/src/main/cpp/nanogl_desktop_session.cpp)
target_compile_features(nanogl_desktop_session PRIVATE cxx_std_17)
target_include_directories(nanogl_desktop_session PUBLIC "${CMAKE_CURRENT_LIST_DIR}/../include")
target_link_libraries(nanogl_desktop_session PRIVATE nanogl_frontend nanogl_gles_dispatch GLESv3)
target_compile_options(nanogl_desktop_session PRIVATE -Wall -Wextra -Wpedantic)

# LWJGL FunctionProvider proc-address bridge; desktop backend only.
add_library(nanogl_lwjgl_bridge SHARED ../src/lwjgl_bridge.cpp)
target_compile_features(nanogl_lwjgl_bridge PRIVATE cxx_std_17)
target_include_directories(nanogl_lwjgl_bridge PUBLIC "${CMAKE_CURRENT_LIST_DIR}/../include")
target_link_libraries(nanogl_lwjgl_bridge PRIVATE nanogl_desktop_gl_abi)
target_compile_options(nanogl_lwjgl_bridge PRIVATE -Wall -Wextra -Wpedantic)

# Conservative standard gl* entrypoint resolver. Unsupported functions resolve to NULL.
add_library(nanogl_gl_entrypoints SHARED app/src/main/cpp/nanogl_gl_entrypoints.cpp)
target_compile_features(nanogl_gl_entrypoints PRIVATE cxx_std_17)
target_include_directories(nanogl_gl_entrypoints PUBLIC "${CMAKE_CURRENT_LIST_DIR}/../include")
target_link_libraries(nanogl_gl_entrypoints PRIVATE nanogl_desktop_session)
target_compile_options(nanogl_gl_entrypoints PRIVATE -Wall -Wextra -Wpedantic)
