# Typed desktop OpenGL dispatch

Status: typed dispatch foundation only; not yet connected to the GLES translator or Minecraft runtime.

The public header defines exact C-compatible signatures for a conservative set of desktop GL functions: queries, basic state, drawing, buffers, shader/program lifecycle, and common uniforms. A backend fills the table by assigning functions with matching signatures. NanoGL validates ABI version, structure size, and every required slot before copying it.

This design avoids converting raw generic resolver pointers into typed function pointers and avoids aliasing GLES symbols as desktop GL. The table itself does not implement desktop GL semantics, GLES translation, state virtualization, shader conversion, error mapping, or fallback behavior. The existing LWJGL bridge is not yet wired to this table.

The architecture follows the MobileGlues reference principle that desktop entrypoints require explicit semantic wrappers. Reference source: https://github.com/MobileGL-Dev/MobileGlues

Next: implement and test wrappers against NanoGL's GLES frontend, then expand the table only after pinning the actual LWJGL native requirements for the target Minecraft runtime.
