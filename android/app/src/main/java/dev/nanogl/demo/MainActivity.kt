package dev.nanogl.demo

import android.app.Activity
import android.os.Bundle
import android.view.SurfaceHolder
import android.view.SurfaceView
import android.view.Gravity
import android.view.View
import android.view.ViewGroup
import android.widget.AdapterView
import android.widget.ArrayAdapter
import android.widget.LinearLayout
import android.widget.Spinner
import android.widget.TextView
import android.graphics.Color
import java.util.concurrent.atomic.AtomicBoolean

class MainActivity : Activity(), SurfaceHolder.Callback {
    companion object {
        init { System.loadLibrary("nanogl_android") }
        private val profiles = listOf(
            Profile("Eco", 0.65f, 30),
            Profile("Balanced", 0.85f, 60),
            Profile("Extreme", 0.60f, 90),
            Profile("Unlimited", 1.00f, 0)
        )
    }

    private data class Profile(val name: String, val scale: Float, val fpsCap: Int)

    private external fun nativeStart(surface: android.view.Surface): String
    private external fun nativeDraw(): String
    private external fun nativeSetRenderScale(scale: Float)
    private external fun nativeStop()

    private lateinit var status: TextView
    private lateinit var profilePicker: Spinner
    private val running = AtomicBoolean(false)
    private var renderThread: Thread? = null
    @Volatile private var selectedProfile = profiles[1]
    @Volatile private var deviceInfo = "NanoGL preview - waiting for surface"

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        val root = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            setBackgroundColor(Color.rgb(10, 18, 28))
            setPadding(12, 8, 12, 8)
        }
        status = TextView(this).apply {
            text = deviceInfo
            textSize = 13f
            setTextColor(Color.WHITE)
            gravity = Gravity.CENTER_VERTICAL
            setPadding(8, 6, 8, 6)
        }
        profilePicker = Spinner(this)
        profilePicker.adapter = ArrayAdapter(
            this,
            android.R.layout.simple_spinner_dropdown_item,
            profiles.map { "${it.name}  •  ${if (it.fpsCap == 0) "Uncapped" else "${it.fpsCap} FPS"}  •  ${(it.scale * 100).toInt()}% scale" }
        )
        profilePicker.setSelection(1, false)
        profilePicker.onItemSelectedListener = object : AdapterView.OnItemSelectedListener {
            override fun onItemSelected(parent: AdapterView<*>?, view: View?, position: Int, id: Long) {
                selectedProfile = profiles[position]
                nativeSetRenderScale(selectedProfile.scale)
                updateStatus()
            }
            override fun onNothingSelected(parent: AdapterView<*>?) = Unit
        }

        val surfaceView = SurfaceView(this)
        surfaceView.holder.addCallback(this)
        root.addView(status, LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, 62))
        root.addView(profilePicker, LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, 52))
        root.addView(surfaceView, LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, 0, 1f))
        setContentView(root)
        nativeSetRenderScale(selectedProfile.scale)
    }

    override fun surfaceCreated(holder: SurfaceHolder) {
        deviceInfo = nativeStart(holder.surface)
        updateStatus()
        if (deviceInfo.startsWith("READY")) startLoop()
    }

    private fun updateStatus(fps: Double? = null) {
        val profile = selectedProfile
        val rate = if (profile.fpsCap == 0) "uncapped" else "cap ${profile.fpsCap}"
        val fpsText = fps?.let { "  •  ${String.format("%.1f", it)} FPS" } ?: ""
        runOnUiThread {
            status.text = "$deviceInfo\n${profile.name} • ${(profile.scale * 100).toInt()}% render scale • $rate$fpsText"
        }
    }

    private fun startLoop() {
        running.set(true)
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

                val cap = selectedProfile.fpsCap
                if (cap > 0) {
                    val frameBudget = 1_000_000_000L / cap
                    val remaining = frameBudget - (System.nanoTime() - frameStart)
                    if (remaining > 0) {
                        try {
                            val millis = remaining / 1_000_000L
                            val nanos = (remaining % 1_000_000L).toInt()
                            Thread.sleep(millis, nanos)
                        } catch (_: InterruptedException) {
                            break
                        }
                    }
                }

                val now = System.nanoTime()
                if (now - lastReport >= 1_000_000_000L) {
                    val fps = frames * 1_000_000_000.0 / (now - lastReport)
                    updateStatus(fps)
                    frames = 0
                    lastReport = now
                }
            }
            running.set(false)
        }.apply { name = "NanoGL-Render-Test"; start() }
    }

    override fun surfaceChanged(holder: SurfaceHolder, format: Int, width: Int, height: Int) = Unit

    override fun surfaceDestroyed(holder: SurfaceHolder) {
        running.set(false)
        renderThread?.join(1000)
        renderThread = null
        nativeStop()
        deviceInfo = "NanoGL - surface stopped"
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
