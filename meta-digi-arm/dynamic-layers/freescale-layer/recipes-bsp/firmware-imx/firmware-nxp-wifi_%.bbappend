# Copyright (C) 2024-2026, Digi International Inc.

FILESEXTRAPATHS:prepend := "${THISDIR}/${PN}:"

LIC_FILES_CHKSUM = "file://LICENSE.txt;md5=bc649096ad3928ec06a8713b8d787eac"

SRC_URI = "${IMX_FIRMWARE_SRC};branch=${SRCBRANCH}"
IMX_FIRMWARE_SRC ?= "git://github.com/nxp-imx/imx-firmware.git;protocol=https"
SRCBRANCH = "lf-6.18.20_2.0.0"
SRCREV = "cc78ca8b1ee28ff741bcc160246f61b008f6c89f"

SRC_URI:append = " \
    file://sd_w61x_v1.bin.se \
    file://sduart_nw61x_v1.bin.se \
    file://uartspi_n61x_v1.bin.se \
"

do_install:append() {
    install -d ${D}${nonarch_base_libdir}/firmware/nxp

    install -m 0644 ${UNPACKDIR}/sd_w61x_v1.bin.se ${D}${nonarch_base_libdir}/firmware/nxp/
    install -m 0644 ${UNPACKDIR}/sduart_nw61x_v1.bin.se ${D}${nonarch_base_libdir}/firmware/nxp/
    install -m 0644 ${UNPACKDIR}/uartspi_n61x_v1.bin.se ${D}${nonarch_base_libdir}/firmware/nxp/
}

PACKAGES =+ " \
    ${PN}-nxpaw693-sdio \
"
RDEPENDS:${PN}-all-sdio += " \
    ${PN}-nxpaw693-sdio \
"
FILES:${PN}-nxpaw693-sdio += " \
    ${nonarch_base_libdir}/firmware/nxp/sdiw693_wlan_v1.bin.se \
    ${nonarch_base_libdir}/firmware/nxp/sduartiw693_combo_v1.bin.se \
    ${nonarch_base_libdir}/firmware/nxp/uartiw693_bt_v1.bin.se \
"
RDEPENDS:${PN}-nxpaw693-sdio += "${PN}-nxp-common"
