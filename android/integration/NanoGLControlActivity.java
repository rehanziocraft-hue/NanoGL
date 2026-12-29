package top.mobilegl.plugin;
import android.app.Activity;
import android.os.Bundle;
import android.widget.LinearLayout;
import android.widget.SeekBar;
import android.widget.Switch;
import android.widget.TextView;
import java.util.Locale;
/** NanoGL policy diagnostics hosted in the MobileGL plugin app. */
public final class NanoGLControlActivity extends Activity {
    private TextView status;
    private TextView scaleValue;
    private boolean nativeReady;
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
            if (!nativeReady) status.setText("NanoGL ABI mismatch. Controls disabled.");
        } catch (LinkageError error) {
            status.setText("NanoGL native library unavailable: " + error.getMessage());
        }
        scaleValue = text("Render-scale controls locked until the MobileGL backend endpoint is connected.", 15); root.addView(scaleValue);
        SeekBar scale = new SeekBar(this); scale.setMax(60);
        scale.setProgress(nativeReady ? Math.round((NanoGLControl.nativeGetScale() - 0.40f) * 100f) : 35);
        scale.setEnabled(false);
        scale.setOnSeekBarChangeListener(new SeekBar.OnSeekBarChangeListener() {
            @Override public void onProgressChanged(SeekBar bar, int progress, boolean fromUser) {
                if (nativeReady && fromUser) {
                    float applied = NanoGLControl.nativeSetScale(0.40f + progress / 100.0f);
                    scaleValue.setText(String.format(Locale.ROOT, "NanoGL policy: %.0f%%", applied * 100f));
                }
            }
            @Override public void onStartTrackingTouch(SeekBar bar) {}
            @Override public void onStopTrackingTouch(SeekBar bar) {}
        });
        root.addView(scale);
        Switch adaptive = new Switch(this);
        adaptive.setText("Adaptive render scale (waiting for backend endpoint)");
        adaptive.setTextColor(0xFFE8EEF5);
        adaptive.setChecked(false); adaptive.setEnabled(false);
        adaptive.setOnCheckedChangeListener((button, checked) -> {
            if (nativeReady) NanoGLControl.nativeSetAdaptive(checked);
        });
        root.addView(adaptive);
        root.addView(text("Live hook: MobileGL reports successful-present intervals to NanoGL for telemetry only. This is present cadence, "
                + "not GPU execution time. Render-scale and adaptive controls are locked until a safe "
                + "renderer-owned-thread endpoint is implemented. MobileGL remains the sole EGL/OpenGL context owner.", 13));
        TextView telemetry = text("MobileGL present telemetry: waiting for successful EGL presents.", 13);
        root.addView(telemetry);
        if (nativeReady) {
            long frames = NanoGLControl.nativeGetFrameCount();
            long frameNs = NanoGLControl.nativeGetLastFrameTimeNs();
            telemetry.setText("MobileGL presents observed: " + frames + "; last present interval "
                    + frameNs + " ns. Render-scale application: not connected.");
            scaleValue.setText(String.format(Locale.ROOT, "NanoGL policy: %.0f%%",
                    NanoGLControl.nativeGetScale() * 100f));
            status.setText("NanoGL Rust ABI v2 loaded. Present hook is active when MobileGL loads the companion library.");
        }
        setContentView(NavBar.wrap(this, root, NavBar.TAB_NANOGL));
    }
}
