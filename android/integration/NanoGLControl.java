package top.mobilegl.plugin;
/** JNI facade for NanoGL's Rust policy core; it never owns EGL. */
public final class NanoGLControl {
    static { System.loadLibrary("nanogl_control"); }
    private NanoGLControl() {}
    public static native int nativeGetAbiVersion();
    public static native float nativeGetScale();
    public static native float nativeSetScale(float scale);
    public static native boolean nativeIsAdaptive();
    public static native void nativeSetAdaptive(boolean enabled);
    public static native long nativeGetFrameCount();
    public static native long nativeGetLastFrameTimeNs();
}
