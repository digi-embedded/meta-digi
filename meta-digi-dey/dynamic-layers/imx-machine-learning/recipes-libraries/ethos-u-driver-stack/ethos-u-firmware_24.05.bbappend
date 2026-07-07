# Copyright 2024-2026, Digi International Inc.

FILESEXTRAPATHS:prepend := "${THISDIR}/${BPN}:"

SRCBRANCH = "lf-6.18.20_2.0.0"
SRCREV = "004f19ade1f613a5d2c81f603d070d81cf4e1607"

SRC_URI:append:ccimx93 = " file://ethosu_firmware"

UNPACK_POSTFUNC = ""
UNPACK_POSTFUNC:ccimx93 = "copy_ethos_u_fw"
copy_ethos_u_fw() {
	cp -f ${UNPACKDIR}/ethosu_firmware ${S}
}
do_unpack[postfuncs] += "${UNPACK_POSTFUNC}"
