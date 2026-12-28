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
    'add_subdirectory("\${CMAKE_CURRENT_LIST_DIR}/../../../../../../nanogl/android/integration" '
    '"\${CMAKE_CURRENT_BINARY_DIR}/nanogl-control")\n'
)
if "nanogl/android/integration" not in cmake_text:
    cmake.write_text(cmake_text + integration_cmake)

print("NanoGL control module overlaid into the single MobileGL plugin application.")
