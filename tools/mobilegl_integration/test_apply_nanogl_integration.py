#!/usr/bin/env python3
"""Regression test for the NanoGL-to-MobileGL source overlay."""
from pathlib import Path
import subprocess
import sys
import tempfile

SCRIPT = Path(__file__).with_name("apply_nanogl_integration.py")


def make_fixture(root: Path) -> Path:
    app = root / "android-plugin/app"
    (app / "src/main/java/top/mobilegl/plugin").mkdir(parents=True)
    (app / "src/trace/cpp").mkdir(parents=True)
    (app / "src/main").mkdir(parents=True, exist_ok=True)
    (app / "src/main/java/top/mobilegl/plugin/NavBar.java").write_text(
        "public class NavBar {\n"
        " public static final int TAB_TEST = 2;\n"
        ' addTab(activity, bar, "Test", TestActivity.class, currentTab == TAB_TEST);\n'
        "}\n"
    )
    (app / "src/main/AndroidManifest.xml").write_text(
        "<manifest><application>\n    </application></manifest>\n"
    )
    (app / "src/trace/cpp/CMakeLists.txt").write_text("project(plugin)\n")
    egl = root / "MobileGL/MG_Impl/EGLImpl/EGLImpl.cpp"
    egl.parent.mkdir(parents=True)
    egl.write_text(
        "#include <atomic>\n"
        "namespace {\n"
        "        Bool FrameRateLogEnabled() { return false; }\n"
        "}\n"
        "void PresentPath() {\n"
        "        NoteSwapForFrameRateLog();\n"
        "        return EGL_TRUE;\n"
        "}\n"
        "void FailedPresentPath() {\n"
        "        return EGL_FALSE;\n"
        "}\n"
    )
    return root


def main() -> None:
    with tempfile.TemporaryDirectory(prefix="nanogl-overlay-test-") as tmp:
        fixture = make_fixture(Path(tmp) / "mobilegl")
        for _ in range(2):
            subprocess.run(
                [sys.executable, str(SCRIPT), str(fixture)],
                check=True,
                capture_output=True,
                text=True,
            )
        egl = (fixture / "MobileGL/MG_Impl/EGLImpl/EGLImpl.cpp").read_text()
        assert egl.count("NANOGL_MOBILEGL_PRESENT_HOOK") == 1
        assert egl.count("NoteNanoGLSuccessfulPresent();") == 1
        assert "NoteSwapForFrameRateLog();\n        NoteNanoGLSuccessfulPresent();\n        return EGL_TRUE;" in egl
        failed_path = egl.split("void FailedPresentPath()", 1)[1]
        assert "NoteNanoGLSuccessfulPresent();" not in failed_path
        assert egl.count("#include <dlfcn.h>") == 1
        nav = (fixture / "android-plugin/app/src/main/java/top/mobilegl/plugin/NavBar.java").read_text()
        assert nav.count("TAB_NANOGL") == 2
        manifest = (fixture / "android-plugin/app/src/main/AndroidManifest.xml").read_text()
        assert manifest.count("NanoGLControlActivity") == 1
        cmake = (fixture / "android-plugin/app/src/trace/cpp/CMakeLists.txt").read_text()
        assert cmake.count("nanogl/android/integration") == 1

        activity = (fixture / "android-plugin/app/src/main/java/top/mobilegl/plugin/NanoGLControlActivity.java").read_text()
        assert "telemetryHandler.postDelayed(this, 500)" in activity
        assert "onResume()" in activity and "onPause()" in activity
        assert "scale.setEnabled(false)" in activity
        assert "adaptive.setChecked(false); adaptive.setEnabled(false)" in activity
        assert "not GPU execution time" in activity

        repo = SCRIPT.resolve().parents[2]
        rust = (repo / "rust-core/src/lib.rs").read_text()
        jni = (repo / "android/integration/nanogl_control_jni.cpp").read_text()
        assert "static ADAPTIVE_ENABLED: AtomicBool = AtomicBool::new(false);" in rust
        callback = jni.split("void nanogl_mobilegl_on_present", 1)[1].split("\n}", 1)[0]
        assert "nanogl_core_record_frame(present_interval_ns);" in callback
        assert "nanogl_core_adaptive_update" not in callback

        # The overlay must fail closed when the upstream success-path anchor drifts.
        bad_fixture = make_fixture(Path(tmp) / "bad-mobilegl")
        bad_egl = bad_fixture / "MobileGL/MG_Impl/EGLImpl/EGLImpl.cpp"
        bad_egl.write_text(bad_egl.read_text().replace(
            "NoteSwapForFrameRateLog();", "NoteSwapForFrameRateLogMissing();"
        ))
        result = subprocess.run(
            [sys.executable, str(SCRIPT), str(bad_fixture)],
            capture_output=True,
            text=True,
        )
        assert result.returncode != 0
        assert "Could not find successful EGL present hook anchor" in result.stderr

    print("NanoGL MobileGL overlay regression tests passed (idempotency, success/failure paths, and fail-closed drift detection).")


if __name__ == "__main__":
    main()
