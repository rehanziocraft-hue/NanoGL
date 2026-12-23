package dev.nanogl.demo

import android.app.Activity
import android.os.Bundle
import android.view.SurfaceHolder
import android.view.SurfaceView
import android.widget.TextView
import android.widget.LinearLayout
import android.graphics.Color
import android.view.Gravity
import android.view.ViewGroup
import java.util.concurrent.atomic.AtomicBoolean

class MainActivity : Activity(), SurfaceHolder.Callback {
    companion object { init { System.loadLibrary("nanogl_android") } }
    private external fun nativeStart(surface: android.view.Surface): String
    private external fun nativeDraw(): String
    private external fun nativeStop()
    private lateinit var status: TextView
    private val running = AtomicBoolean(false)
    private var renderThread: Thread? = null

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        val root = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            setBackgroundColor(Color.rgb(10, 18, 28))
        }
        status = TextView(this).apply {
            text = "NanoGL preview - waiting for surface"
            textSize = 14f
            setTextColor(Color.WHITE)
            gravity = Gravity.CENTER_VERTICAL
            setPadding(18, 10, 18, 10)
        }
        val view = SurfaceView(this)
        view.holder.addCallback(this)
        root.addView(status, LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, 54))
        root.addView(view, LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, 0, 1f))
        setContentView(root)
    }

    override fun surfaceCreated(holder: SurfaceHolder) {
        val result = nativeStart(holder.surface)
        status.text = result
        if (result.startsWith("READY")) startLoop()
    }

    private fun startLoop() {
        running.set(true)
        renderThread = Thread {
            var frames = 0
            var last = System.nanoTime()
            while (running.get()) {
                val result = nativeDraw()
                frames++
                val now = System.nanoTime()
                if (now - last >= 1_000_000_000L) {
                    val fps = frames * 1_000_000_000.0 / (now - last)
                    runOnUiThread { status.text = result + " - " + String.format("%.1f", fps) + " FPS" }
                    frames = 0
                    last = now
                }
                try { Thread.sleep(1) } catch (_: InterruptedException) { break }
            }
        }.apply { name = "NanoGL-Render-Test"; start() }
    }

    override fun surfaceChanged(holder: SurfaceHolder, format: Int, width: Int, height: Int) = Unit

    override fun surfaceDestroyed(holder: SurfaceHolder) {
        running.set(false)
        renderThread?.join(1000)
        renderThread = null
        nativeStop()
        status.text = "NanoGL - surface stopped"
    }

    override fun onDestroy() {
        running.set(false)
        nativeStop()
        super.onDestroy()
    }
}
