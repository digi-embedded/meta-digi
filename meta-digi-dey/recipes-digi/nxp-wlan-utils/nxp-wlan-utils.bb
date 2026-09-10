# Copyright (C) 2025-2026, Digi International Inc.

DESCRIPTION = "Prebuilt Wi-Fi tools for NXP IW61x chip"
SECTION = "Binaries"
LICENSE = "CLOSED"
SRC_URI = " \
	file://mlanutl \
	file://mlanwls \
	file://nanapp \
"

S = "${UNPACKDIR}"

INSANE_SKIP:${PN} += "already-stripped file-rdeps"

do_install() {
    install -d ${D}${bindir}
    install -m 0755 ${UNPACKDIR}/mlanutl ${D}${bindir}
    install -m 0755 ${UNPACKDIR}/mlanwls ${D}${bindir}
    install -m 0755 ${UNPACKDIR}/nanapp ${D}${bindir}
}

COMPATIBLE_MACHINE = "(ccimx91|ccimx93)"
