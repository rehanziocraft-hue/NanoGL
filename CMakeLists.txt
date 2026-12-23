cmake_minimum_required(VERSION 3.16)
project(NanoGL VERSION 0.1.0 LANGUAGES CXX)

option(NANOGL_BUILD_TESTS "Build NanoGL tests" ON)

add_library(nanogl STATIC
    src/renderer.cpp
)
add_library(NanoGL::NanoGL ALIAS nanogl)

target_include_directories(nanogl
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)
target_compile_features(nanogl PUBLIC cxx_std_17)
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
endif()
