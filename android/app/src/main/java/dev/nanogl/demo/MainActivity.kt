package dev.nanogl.demo

import android.app.Activity
import android.os.Bundle
import android.view.Gravity
import android.view.Surface
import android.view.SurfaceHolder
import android.view.SurfaceView
import android.view.View
import android.view.animation.DecelerateInterpolator
import android.widget.Button
import android.widget.LinearLayout
import android.widget.TextView
import android.graphics.Color
import android.graphics.drawable.GradientDrawable
import java.util.concurrent.atomic.AtomicBoolean

class MainActivity : Activity(), SurfaceHolder.Callback {
    companion object {
        init { System.loadLibrary("nanogl_android") }
    }

    private external fun nativeStart(surface: Surface): String
    private external fun nativeDraw(): String
    private external fun nativeSetRenderScale(scale: Float)
    private external fun nativeSetAdaptive(enabled: Boolean)
    private external fun nativeStop()

    private lateinit var status: TextView
    private val running = AtomicBoolean(false)
    private var renderThread: Thread? = null
    @Volatile private var renderScale = 0.75f
    @Volatile private var adaptiveEnabled = true
    @Volatile private var deviceInfo = "NanoGL Rust - waiting for surface"

    private fun dp(value: Int): Int = (value * resources.displayMetrics.density).toInt()

    private fun panel(color: Int = 0xCC142638.toInt()) = GradientDrawable().apply {
        shape = GradientDrawable.RECTANGLE
        setColor(color)
        cornerRadius = dp(20).toFloat()
        setStroke(dp(1), 0x5538DDF5)
    }

    private fun label(value: String, size: Float, color: Int, bold: Boolean = false) =
        TextView(this).apply {
            text = value
            textSize = size
            setTextColor(color)
            if (bold) setTypeface(typeface, android.graphics.Typeface.BOLD)
            gravity = Gravity.CENTER_VERTICAL
        }

    private fun enter(view: View, delay: Long) {
        view.alpha = 0f
        view.translationY = dp(12).toFloat()
        view.animate().alpha(1f).translationY(0f).setStartDelay(delay)
            .setDuration(350).setInterpolator(DecelerateInterpolator()).start()
    }

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        window.statusBarColor = Color.rgb(7, 13, 24)
        window.navigationBarColor = Color.rgb(7, 13, 24)

        val root = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            setBackgroundColor(Color.rgb(7, 13, 24))
            setPadding(dp(16), dp(14), dp(16), dp(12))
        }
        val header = LinearLayout(this).apply { orientation = LinearLayout.VERTICAL }
        header.addView(label("N A N O G L", 12f, 0xFF54E7F2.toInt(), true))
        header.addView(label("NanoGL Rust Renderer", 25f, Color.WHITE, true))
        header.addView(label("Independent Rust Core • Android GLES", 12f, 0xFF9CB5C9.toInt()))
        root.addView(header, LinearLayout.LayoutParams(-1, dp(76)))

        val statusPanel = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            background = panel()
            setPadding(dp(14), dp(10), dp(14), dp(10))
        }
        status = label("Checking NanoGL Rust Core…", 12f, 0xFFE5F7FF.toInt())
        statusPanel.addView(label("NATIVE STATUS", 10f, 0xFF55DFE9.toInt(), true))
        statusPanel.addView(status)
        root.addView(statusPanel, LinearLayout.LayoutParams(-1, dp(96)).apply {
            bottomMargin = dp(10)
        })

        val controls = LinearLayout(this).apply {
            orientation = LinearLayout.HORIZONTAL
            gravity = Gravity.CENTER
            background = panel(0xAA102033.toInt())
            setPadding(dp(8), dp(6), dp(8), dp(6))
        }
        controls.addView(label("RENDER SCALE", 10f, 0xFF55DFE9.toInt(), true),
            LinearLayout.LayoutParams(0, dp(44), 1f))
        listOf(0.5f, 0.75f, 1.0f).forEach { scale ->
            val button = Button(this).apply {
                text = "${(scale * 100).toInt()}%"
                textSize = 11f
                isAllCaps = false
                setOnClickListener {
                    renderScale = scale
                    adaptiveEnabled = false
                    nativeSetAdaptive(false)
                    nativeSetRenderScale(scale)
                    updateStatus()
                }
            }
            controls.addView(button, LinearLayout.LayoutParams(dp(72), dp(44)))
        }
        val autoButton = Button(this).apply {
            text = "AUTO ON"
            textSize = 11f
            isAllCaps = false
            setOnClickListener {
                adaptiveEnabled = !adaptiveEnabled
                nativeSetAdaptive(adaptiveEnabled)
                text = if (adaptiveEnabled) "AUTO ON" else "AUTO OFF"
                updateStatus()
            }
        }
        controls.addView(autoButton, LinearLayout.LayoutParams(dp(76), dp(44)))
        root.addView(controls, LinearLayout.LayoutParams(-1, dp(60)).apply {
            bottomMargin = dp(10)
        })

        val previewPanel = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            background = panel(0x99101D2C.toInt())
            setPadding(dp(8), dp(8), dp(8), dp(8))
        }
        previewPanel.addView(label("EGL / GLES PREVIEW", 10f, 0xFF55DFE9.toInt(), true)
            .apply { setPadding(dp(8), 0, dp(8), dp(8)) })
        val surface = SurfaceView(this)
        surface.holder.addCallback(this)
        previewPanel.addView(surface, LinearLayout.LayoutParams(-1, 0, 1f))
        root.addView(previewPanel, LinearLayout.LayoutParams(-1, 0, 1f))
        root.addView(label("NANOGL RUST CORE TEST • NOT YET A MINECRAFT RUNTIME", 9f,
            0xFF6F8DA5.toInt()).apply {
            gravity = Gravity.CENTER
            setPadding(0, dp(8), 0, 0)
        })

        setContentView(root)
        nativeSetRenderScale(renderScale)
        nativeSetAdaptive(true)
        updateStatus()
        enter(header, 0)
        enter(statusPanel, 60)
        enter(controls, 120)
        enter(previewPanel, 180)
    }

    private fun updateStatus(fps: Double? = null) {
        val rate = fps?.let { "\nPreview: ${String.format("%.1f", it)} FPS" } ?: ""
        runOnUiThread {
            status.text = "${deviceInfo}\nNanoGL Rust Core • ${if (adaptiveEnabled) "Adaptive 60 FPS target" else "Manual ${(renderScale * 100).toInt()}% scale"}$rate"
        }
    }

    private fun startLoop() {
        if (!running.compareAndSet(false, true)) return
        renderThread = Thread {
            var frames = 0
            var lastReport = System.nanoTime()
            while (running.get()) {
                val frameStart = System.nanoTime()
                val result = nativeDraw()
                if (result.startsWith("ERROR")) {
                    deviceInfo = result
                    updateStatus()
                    break
                }
                frames++
                val remaining = 16_666_667L - (System.nanoTime() - frameStart)
                if (remaining > 0) try {
                    Thread.sleep(remaining / 1_000_000L, (remaining % 1_000_000L).toInt())
                } catch (_: InterruptedException) { break }
                val now = System.nanoTime()
                if (now - lastReport >= 1_000_000_000L) {
                    updateStatus(frames * 1_000_000_000.0 / (now - lastReport))
                    frames = 0
                    lastReport = now
                }
            }
            running.set(false)
        }.apply { name = "NanoGL-Rust-Render-Test"; start() }
    }

    override fun surfaceCreated(holder: SurfaceHolder) {
        deviceInfo = nativeStart(holder.surface)
        updateStatus()
        if (deviceInfo.startsWith("READY")) startLoop()
    }

    override fun surfaceChanged(holder: SurfaceHolder, format: Int, width: Int, height: Int) = Unit

    override fun surfaceDestroyed(holder: SurfaceHolder) {
        running.set(false)
        renderThread?.join(1000)
        renderThread = null
        nativeStop()
        deviceInfo = "NanoGL Rust - surface stopped"
        updateStatus()
    }

    override fun onDestroy() {
        running.set(false)
        renderThread?.join(1000)
        renderThread = null
        nativeStop()
        super.onDestroy()
    }
}
