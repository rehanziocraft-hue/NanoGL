# Launcher plugin packaging template

This folder is intentionally a template, not an installable renderer plugin.

Different launchers use different discovery rules. Do not copy a plugin manifest into the preview app or publish it as a working renderer until the target launcher's runtime ABI has been implemented and tested.

For each launcher, create a separate package variant with its verified metadata, native library names, ABI filters, environment variables, Minecraft version gates, and fallback behavior.
