# Copyright (C) 2026, Digi International Inc.

SUMMARY = "emmc-info eMMC health monitor"
DESCRIPTION = "Display eMMC health indicators from EXT_CSD"
SECTION = "base"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

FILESEXTRAPATHS:prepend := "${THISDIR}/${BPN}:"

SRC_URI = " \
    file://emmc-info.c \
"

S = "${WORKDIR}"

do_configure[noexec] = "1"

do_compile() {
	${CC} ${CFLAGS} ${CPPFLAGS} ${LDFLAGS} \
		-o emmc-info \
		${WORKDIR}/emmc-info.c
}

do_install() {
	install -d ${D}${bindir}
	install -m 0755 ${WORKDIR}/emmc-info ${D}${bindir}/emmc-info
}
