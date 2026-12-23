package dev.nanogl.demo

import android.app.Activity
import android.os.Bundle
import android.view.SurfaceHolder
import android.view.SurfaceView
import android.view.Gravity
import android.view.View
import android.view.ViewGroup
import android.view.animation.DecelerateInterpolator
import android.widget.AdapterView
import android.widget.ArrayAdapter
import android.widget.LinearLayout
import android.widget.Spinner
import android.widget.TextView
import android.graphics.Color
import android.graphics.drawable.GradientDrawable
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

    private fun glass(color: Int = 0xCC142638.toInt()): GradientDrawable =
        GradientDrawable().apply {
            shape = GradientDrawable.RECTANGLE
            setColor(color)
            cornerRadius = dp(22).toFloat()
            setStroke(dp(1), 0x5538DDF5)
        }

    private fun dp(value: Int): Int = (value * resources.displayMetrics.density).toInt()

    private fun text(value: String, size: Float, color: Int, bold: Boolean = false) =
        TextView(this).apply {
            text = value
            textSize = size
            setTextColor(color)
            if (bold) setTypeface(typeface, android.graphics.Typeface.BOLD)
            gravity = Gravity.CENTER_VERTICAL
        }

    private fun enter(view: View, delay: Long) {
        view.alpha = 0f
        view.translationY = dp(16).toFloat()
        view.animate().alpha(1f).translationY(0f).setStartDelay(delay)
            .setDuration(420).setInterpolator(DecelerateInterpolator()).start()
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

        val header = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            setPadding(dp(4), dp(4), dp(4), dp(14))
        }
        header.addView(text("N A N O G L", 12f, 0xFF54E7F2.toInt(), true))
        header.addView(text("Graphics Control", 27f, Color.WHITE, true))
        header.addView(text("Liquid Glass • Performance Lab", 13f, 0xFF9CB5C9.toInt()))
        root.addView(header)

        val statusCard = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            background = glass()
            setPadding(dp(16), dp(12), dp(16), dp(12))
            elevation = dp(5).toFloat()
        }
        status = text(deviceInfo, 12f, 0xFFE5F7FF.toInt())
        status.minHeight = dp(58)
        statusCard.addView(text("LIVE RENDER STATUS", 10f, 0xFF55DFE9.toInt(), true))
        statusCard.addView(status)
        root.addView(statusCard, LinearLayout.LayoutParams(-1, dp(112)).apply { bottomMargin = dp(12) })

        val profileCard = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            background = glass(0xAA102033.toInt())
            setPadding(dp(14), dp(8), dp(14), dp(8))
        }
        profileCard.addView(text("PERFORMANCE PROFILE", 10f, 0xFF55DFE9.toInt(), true))
        profilePicker = Spinner(this)
        profilePicker.adapter = ArrayAdapter(
            this, android.R.layout.simple_spinner_dropdown_item,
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
        profileCard.addView(profilePicker)
        root.addView(profileCard, LinearLayout.LayoutParams(-1, dp(94)).apply { bottomMargin = dp(12) })

        val previewCard = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            background = glass(0x99101D2C.toInt())
            setPadding(dp(8), dp(8), dp(8), dp(8))
        }
        previewCard.addView(text("RENDER PREVIEW", 10f, 0xFF55DFE9.toInt(), true).apply {
            setPadding(dp(8), dp(2), dp(8), dp(8))
        })
        val surfaceView = SurfaceView(this)
        surfaceView.holder.addCallback(this)
        previewCard.addView(surfaceView, LinearLayout.LayoutParams(-1, 0, 1f))
        root.addView(previewCard, LinearLayout.LayoutParams(-1, 0, 1f))
        root.addView(text("NANOGL  •  ANDROID PREVIEW BUILD", 9f, 0xFF6F8DA5.toInt()).apply {
            gravity = Gravity.CENTER
            setPadding(0, dp(10), 0, 0)
        })

        setContentView(root)
        nativeSetRenderScale(selectedProfile.scale)
        enter(header, 0)
        enter(statusCard, 70)
        enter(profileCard, 140)
        enter(previewCard, 210)
    }

    private fun updateStatus(fps: Double? = null) {
        val profile = selectedProfile
        val rate = if (profile.fpsCap == 0) "uncapped" else "cap ${profile.fpsCap}"
        val fpsText = fps?.let { "  •  ${String.format("%.1f", it)} FPS" } ?: ""
        runOnUiThread {
            status.text = "${deviceInfo}\n${profile.name} • ${(profile.scale * 100).toInt()}% render scale • ${rate}${fpsText}"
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
                    val remaining = 1_000_000_000L / cap - (System.nanoTime() - frameStart)
                    if (remaining > 0) try {
                        Thread.sleep(remaining / 1_000_000L, (remaining % 1_000_000L).toInt())
                    } catch (_: InterruptedException) { break }
                }
                val now = System.nanoTime()
                if (now - lastReport >= 1_000_000_000L) {
                    updateStatus(frames * 1_000_000_000.0 / (now - lastReport))
                    frames = 0
                    lastReport = now
                }
            }
            running.set(false)
        }.apply { name = "NanoGL-Render-Test"; start() }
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
