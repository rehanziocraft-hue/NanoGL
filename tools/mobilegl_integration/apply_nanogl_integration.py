#!/usr/bin/env python3
"""Overlay NanoGL's policy module into the pinned MobileGL Android plugin checkout."""
from pathlib import Path
import shutil
import sys

repo = Path(__file__).resolve().parents[2]
mobilegl = Path(sys.argv[1]).resolve()
app = mobilegl / "android-plugin" / "app"
integration = repo / "android" / "integration"

for name in ("NanoGLControl.java", "NanoGLControlActivity.java"):
    destination = app / "src/main/java/top/mobilegl/plugin" / name
    destination.parent.mkdir(parents=True, exist_ok=True)
    shutil.copy2(integration / name, destination)

nav = app / "src/main/java/top/mobilegl/plugin/NavBar.java"
nav_text = nav.read_text()
if "TAB_NANOGL" not in nav_text:
    nav_text = nav_text.replace(
        "public static final int TAB_TEST = 2;",
        "public static final int TAB_TEST = 2;\n    public static final int TAB_NANOGL = 3;"
    )
    nav_text = nav_text.replace(
        'addTab(activity, bar, "Test", TestActivity.class, currentTab == TAB_TEST);',
        'addTab(activity, bar, "Test", TestActivity.class, currentTab == TAB_TEST);\n'
        '        addTab(activity, bar, "NanoGL", NanoGLControlActivity.class, currentTab == TAB_NANOGL);'
    )
    nav.write_text(nav_text)

manifest = app / "src/main/AndroidManifest.xml"
manifest_text = manifest.read_text()
if "NanoGLControlActivity" not in manifest_text:
    marker = "    </application>"
    activity = ('        <activity android:name=".NanoGLControlActivity" '
                'android:exported="false" android:theme="@style/Theme.MobileGLPlugin" />\n')
    if marker not in manifest_text:
        raise SystemExit("Could not find application closing tag in MobileGL manifest")
    manifest.write_text(manifest_text.replace(marker, activity + marker))

cmake = app / "src/trace/cpp/CMakeLists.txt"
cmake_text = cmake.read_text()
integration_cmake = (
    '\n# NanoGL Rust policy core. This module never creates or owns an EGL context.\n'
    'add_subdirectory("${CMAKE_CURRENT_LIST_DIR}/../../../../../../nanogl/android/integration" '
    '"${CMAKE_CURRENT_BINARY_DIR}/nanogl-control")\n'
)
if "nanogl/android/integration" not in cmake_text:
    cmake.write_text(cmake_text + integration_cmake)

print("NanoGL control module overlaid into the single MobileGL plugin application.")

# Add a narrow present-telemetry hook to MobileGL's successful EGL swap path.
# This reports the interval between successful presents; it does not claim GPU time
# and does not alter MobileGL's EGL/context ownership or render resolution.
egl_impl = mobilegl / "MobileGL/MG_Impl/EGLImpl/EGLImpl.cpp"
egl_text = egl_impl.read_text()
hook_include = """#if defined(__ANDROID__)
#include <dlfcn.h>
#endif
"""
if "NANOGL_MOBILEGL_PRESENT_HOOK" not in egl_text:
    include_anchor = "#include <atomic>\n"
    if include_anchor not in egl_text:
        raise SystemExit("Could not find stable include anchor in MobileGL EGLImpl.cpp")
    egl_text = egl_text.replace(include_anchor, include_anchor + hook_include, 1)
    helper_anchor = "        Bool FrameRateLogEnabled() {"
    helper = r"""        // NANOGL_MOBILEGL_PRESENT_HOOK: optional companion ABI, resolved lazily.
        // The callback receives the interval between successful EGL presents.
        void NoteNanoGLSuccessfulPresent() {
#if defined(__ANDROID__)
            using Callback = void (*)(uint64_t);
            static void* library = nullptr;
            static Callback callback = nullptr;
            static std::once_flag loadOnce;
            static std::atomic<uint64_t> lastPresentNs{0};
            // Resolve the companion beside the loaded MobileGL library first. Android
            // linker namespaces do not always search another APK's nativeLibraryDir
            // by soname, even when the launcher loaded both libraries for this process.
            std::call_once(loadOnce, [] {
                Dl_info selfInfo{};
                if (dladdr(reinterpret_cast<void*>(&NoteNanoGLSuccessfulPresent), &selfInfo) != 0
                    && selfInfo.dli_fname != nullptr) {
                    std::string selfPath(selfInfo.dli_fname);
                    const auto separator = selfPath.find_last_of('/');
                    if (separator != std::string::npos) {
                        selfPath.resize(separator + 1);
                        selfPath += "libnanogl_control.so";
                        library = dlopen(selfPath.c_str(), RTLD_NOW | RTLD_LOCAL);
                    }
                }
                // Keep the soname fallback for launchers that expose the companion
                // through the process linker namespace rather than a sibling path.
                if (!library) library = dlopen("libnanogl_control.so", RTLD_NOW | RTLD_LOCAL);
                if (library) callback = reinterpret_cast<Callback>(
                    dlsym(library, "nanogl_mobilegl_on_present"));
            });
            if (!callback) return;
            const auto now = std::chrono::steady_clock::now().time_since_epoch();
            const uint64_t currentNs = static_cast<uint64_t>(
                std::chrono::duration_cast<std::chrono::nanoseconds>(now).count());
            const uint64_t previousNs = lastPresentNs.exchange(currentNs, std::memory_order_relaxed);
            if (previousNs != 0 && currentNs > previousNs) callback(currentNs - previousNs);
#else
            // The companion ABI is Android-plugin-only.
#endif
        }

"""
    if helper_anchor not in egl_text:
        raise SystemExit("Could not find FrameRateLogEnabled anchor in MobileGL EGLImpl.cpp")
    egl_text = egl_text.replace(helper_anchor, helper + helper_anchor, 1)
    present_anchor = "        NoteSwapForFrameRateLog();\n        return EGL_TRUE;"
    present_replacement = "        NoteSwapForFrameRateLog();\n        NoteNanoGLSuccessfulPresent();\n        return EGL_TRUE;"
    if present_anchor not in egl_text:
        raise SystemExit("Could not find successful EGL present hook anchor")
    egl_text = egl_text.replace(present_anchor, present_replacement, 1)
    egl_impl.write_text(egl_text)

# Fail closed if the overlay ever drifts from the one-successful-present contract.
# The hook must run exactly once, after MobileGL's successful swap accounting and
# immediately before the EGL_TRUE return; failed swaps must never be counted.
verified_text = egl_impl.read_text()
hook_marker = "NANOGL_MOBILEGL_PRESENT_HOOK"
hook_call = "NoteNanoGLSuccessfulPresent();"
success_anchor = "NoteSwapForFrameRateLog();\\n        " + hook_call + "\\n        return EGL_TRUE;"
if verified_text.count(hook_marker) != 1:
    raise SystemExit("Expected exactly one NanoGL present-hook definition")
if verified_text.count(hook_call) != 1:
    raise SystemExit("Expected exactly one NanoGL present-hook call")
if success_anchor not in verified_text:
    raise SystemExit("NanoGL present hook is not adjacent to the successful EGL_TRUE path")
if "return EGL_FALSE;\\n        " + hook_call in verified_text:
    raise SystemExit("NanoGL present hook must not run on a failed EGL swap")

print("NanoGL present-telemetry hook patched and structurally verified.")
