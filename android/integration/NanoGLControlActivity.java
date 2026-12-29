package top.mobilegl.plugin;
import android.app.Activity;
import android.os.Bundle;
import android.os.Handler;
import android.os.Looper;
import android.widget.LinearLayout;
import android.widget.SeekBar;
import android.widget.Switch;
import android.widget.TextView;
import java.util.Locale;
/** NanoGL policy diagnostics hosted in the MobileGL plugin app. */
public final class NanoGLControlActivity extends Activity {
    private final Handler telemetryHandler = new Handler(Looper.getMainLooper());
    private TextView status;
    private TextView scaleValue;
    private TextView telemetry;
    private boolean nativeReady;
    private final Runnable telemetryRefresh = new Runnable() {
        @Override public void run() {
            if (!nativeReady || telemetry == null) return;
            long presents = NanoGLControl.nativeGetFrameCount();
            long intervalNs = NanoGLControl.nativeGetLastFrameTimeNs();
            if (intervalNs > 0) {
                double intervalMs = intervalNs / 1_000_000.0;
                double cadenceHz = 1_000_000_000.0 / intervalNs;
                telemetry.setText(String.format(Locale.ROOT,
                        "Successful presents observed: %d\nLast present interval: %.2f ms\nObserved present cadence: %.1f Hz\nRender-scale application: not connected.",
                        presents, intervalMs, cadenceHz));
            } else {
                telemetry.setText("Successful presents observed: " + presents
                        + "\nWaiting for a second successful present interval.\nRender-scale application: not connected.");
            }
            telemetryHandler.postDelayed(this, 500);
        }
    };
    private int dp(int value) { return Math.round(value * getResources().getDisplayMetrics().density); }
    private TextView text(String value, int size) {
        TextView view = new TextView(this);
        view.setText(value); view.setTextSize(size); view.setTextColor(0xFFE8EEF5);
        view.setPadding(dp(8), dp(8), dp(8), dp(8)); return view;
    }
    @Override protected void onCreate(Bundle state) {
        super.onCreate(state);
        LinearLayout root = new LinearLayout(this);
        root.setOrientation(LinearLayout.VERTICAL); root.setPadding(dp(18), dp(18), dp(18), dp(18));
        root.setBackgroundColor(0xFF121820);
        root.addView(text("NANOGL ENGINE", 22));
        root.addView(text("Rust policy core embedded in the MobileGL plugin APK.", 14));
        status = text("Loading NanoGL native core…", 13); root.addView(status);
        try {
            nativeReady = NanoGLControl.nativeGetAbiVersion() == 2;
            if (!nativeReady) status.setText("NanoGL ABI mismatch. Diagnostics disabled.");
        } catch (LinkageError error) {
            status.setText("NanoGL native library unavailable: " + error.getMessage());
        }
        scaleValue = text("Render-scale controls locked until a MobileGL backend endpoint is connected.", 15);
        root.addView(scaleValue);
        SeekBar scale = new SeekBar(this); scale.setMax(60); scale.setEnabled(false);
        scale.setProgress(35); root.addView(scale);
        Switch adaptive = new Switch(this);
        adaptive.setText("Adaptive render scale (backend endpoint not connected)");
        adaptive.setTextColor(0xFFE8EEF5); adaptive.setChecked(false); adaptive.setEnabled(false);
        root.addView(adaptive);
        root.addView(text("MobileGL reports successful EGL presents to NanoGL for telemetry only. "
                + "Present cadence is not GPU execution time or guaranteed Minecraft FPS. "
                + "Render-scale controls remain locked until a safe renderer-owned-thread endpoint is implemented. "
                + "MobileGL remains the sole EGL/OpenGL context owner.", 13));
        telemetry = text("Waiting for successful EGL presents.", 13); root.addView(telemetry);
        if (nativeReady) {
            status.setText("NanoGL Rust ABI v2 loaded. Live present telemetry is available when the companion library resolves.");
        }
        setContentView(NavBar.wrap(this, root, NavBar.TAB_NANOGL));
    }
    @Override protected void onResume() {
        super.onResume();
        if (nativeReady) telemetryHandler.post(telemetryRefresh);
    }
    @Override protected void onPause() {
        telemetryHandler.removeCallbacks(telemetryRefresh);
        super.onPause();
    }
}
