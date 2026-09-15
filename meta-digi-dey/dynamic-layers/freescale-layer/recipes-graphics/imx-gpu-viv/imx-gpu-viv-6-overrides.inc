# Digi: the original imx-gpu-viv-6-overrides.inc in meta-imx is meant to
# replace meta-freescale's imx-gpu-viv-6.inc in the final imx-gpu-viv *.bb
# files. Now that the latest BSP changes have been upstreamed in
# meta-freescale, do the following:
#    * Remove upstreamed logic from our copy of imx-gpu-viv-6-overrides.inc
#      (imx-gpu-viv-6.inc inclusion, "Section 1: Changes to be upstreamed")
#      while leaving the logic that is exclusive to meta-imx ("Section 2:
#      Changes to be kept in meta-imx")
#    * Use the upstream meta-freescale imx-gpu-viv recipes instead of copying
#      the ones from meta-imx to meta-digi
#    * Include imx-gpu-viv-6-overrides.inc in our imx-gpu-viv *.bbappend files,
#      not as a replacement for imx-gpu-viv-6.inc, but as a complimentary
#      inclusion

### Section 2: Changes to be kept in meta-imx ###

PACKAGECONFIG ?= "valgrind"

RDEPENDS:libopenvg-imx += "${@bb.utils.contains('DISTRO_FEATURES', 'systemd', 'systemd-gpuconfig', '', d)}"

# FIXME: Don't add .so to main package
FILES:libvulkan-imx += "${libdir}/libvulkan_VSI${SOLIBS}"
INSANE_SKIP:libvulkan-imx += "dev-so"
FILES:libopenvx-imx += "${libdir}/libOpenVX${SOLIBS}"
INSANE_SKIP:libopenvx-imx += "dev-so dev-deps"
FILES:libopencl-imx += "${libdir}/libOpenCL${SOLIBS}"
INSANE_SKIP:libopencl-imx += "dev-so dev-deps"
FILES:libvdk-imx += "${libdir}/libVDK*${SOLIBS}"
INSANE_SKIP:libvdk-imx += "dev-so"
