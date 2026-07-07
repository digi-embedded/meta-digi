# Copyright (C) 2025, Digi International Inc.

# In terms of the i.MX linux headers, the ones in our fork are identical to the
# ones in the i.MX fork, so there's no reason to download the entire i.MX Linux
# repo to get headers that are already available in ours.
SRC_URI = "${LINUX_GIT_URI};nobranch=1"
# NXP's 'lf-6.18.20-2.0.0' release
SRCREV = "b096ce610e956cc2596006343df8a2a26ed6e019"

do_install:append() {
    install -D -m 0644 ${B}${includedir}/drm/imx_drm.h \
                       ${D}${includedir}/imx/drm/imx_drm.h
}
