# Copyright (C) 2016-2026, Digi International Inc.

SUMMARY = "Digi's system info utility"
SECTION = "base"
LICENSE = "GPL-2.0-only"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/GPL-2.0-only;md5=801f80980d171dd6425610833a22dbe6"

SRC_URI = "file://sysinfo"

S = "${UNPACKDIR}"

RDEPENDS:${PN} += "qrencode"

do_install() {
	install -d ${D}${bindir}
	install -m 0755 sysinfo ${D}${bindir}
}
