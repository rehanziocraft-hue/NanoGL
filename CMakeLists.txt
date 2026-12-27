cmake_minimum_required(VERSION 3.16)
project(NanoGL VERSION 0.1.0 LANGUAGES CXX)

find_package(Threads REQUIRED)

option(NANOGL_BUILD_TESTS "Build NanoGL tests" ON)

add_library(nanogl STATIC
    src/renderer.cpp
    src/desktop_gl_abi.cpp
    src/typed_desktop_gl_dispatch.cpp
    src/lwjgl_bridge.cpp
    src/shader_compat.cpp
    src/object_registry.cpp
    src/gl_state.cpp
    src/frontend_abi.cpp
)
add_library(NanoGL::NanoGL ALIAS nanogl)

target_include_directories(nanogl
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)
target_compile_features(nanogl PUBLIC cxx_std_17)
target_link_libraries(nanogl PUBLIC Threads::Threads)
set_target_properties(nanogl PROPERTIES
    CXX_EXTENSIONS OFF
    POSITION_INDEPENDENT_CODE ON
)

if(MSVC)
    target_compile_options(nanogl PRIVATE /W4 /permissive-)
else()
    target_compile_options(nanogl PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(NANOGL_BUILD_TESTS)
    enable_testing()
    add_executable(nanogl_core_tests tests/core_tests.cpp)
    target_link_libraries(nanogl_core_tests PRIVATE NanoGL::NanoGL)
    add_test(NAME nanogl_core_tests COMMAND nanogl_core_tests)

    add_executable(nanogl_shader_compat_tests tests/shader_compat_tests.cpp)
    target_link_libraries(nanogl_shader_compat_tests PRIVATE NanoGL::NanoGL)
    add_test(NAME nanogl_shader_compat_tests COMMAND nanogl_shader_compat_tests)

    add_executable(nanogl_object_registry_tests tests/object_registry_tests.cpp)
    target_link_libraries(nanogl_object_registry_tests PRIVATE NanoGL::NanoGL)
    add_test(NAME nanogl_object_registry_tests COMMAND nanogl_object_registry_tests)

    add_executable(nanogl_gl_state_tests tests/gl_state_tests.cpp)
    target_link_libraries(nanogl_gl_state_tests PRIVATE NanoGL::NanoGL)
    add_test(NAME nanogl_gl_state_tests COMMAND nanogl_gl_state_tests)

    add_executable(nanogl_frontend_abi_tests tests/frontend_abi_tests.cpp)
    target_link_libraries(nanogl_frontend_abi_tests PRIVATE NanoGL::NanoGL)
    add_test(NAME nanogl_frontend_abi_tests COMMAND nanogl_frontend_abi_tests)

    add_executable(nanogl_desktop_gl_abi_tests tests/desktop_gl_abi_tests.cpp)
    target_link_libraries(nanogl_desktop_gl_abi_tests PRIVATE NanoGL::NanoGL)
    add_test(NAME nanogl_desktop_gl_abi_tests COMMAND nanogl_desktop_gl_abi_tests)

    add_executable(nanogl_typed_desktop_gl_dispatch_tests tests/typed_desktop_gl_dispatch_tests.cpp)
    target_link_libraries(nanogl_typed_desktop_gl_dispatch_tests PRIVATE NanoGL::NanoGL)
    add_test(NAME nanogl_typed_desktop_gl_dispatch_tests COMMAND nanogl_typed_desktop_gl_dispatch_tests)

    add_executable(nanogl_lwjgl_bridge_tests tests/lwjgl_bridge_tests.cpp)
    target_link_libraries(nanogl_lwjgl_bridge_tests PRIVATE NanoGL::NanoGL)
    add_test(NAME nanogl_lwjgl_bridge_tests COMMAND nanogl_lwjgl_bridge_tests)
endif()
