# Copyright (C) 2016-2026, Digi International Inc.

FILESEXTRAPATHS:prepend := "${THISDIR}/${BPN}:"

SRC_URI:append:ccimx6ul = " \
    file://0001-gstimxv4l2-map-dev-video1-to-dev-fb0.patch \
"

PV = "4.11.0+git${SRCPV}"

SRCBRANCH = "MM_04.11.00_2605_L6.18.20"
SRCREV = "e0b7f80ac98c866e9396aff8cd93221b65ba8667"

RDEPENDS:${PN} += "imx-mp4-parser "

INSANE_SKIP:${PN} = "build-deps buildpaths"

INSANE_SKIP:append:mx6-nxp-bsp = " 32bit-time"
