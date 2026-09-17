# Copyright (C) 2023-2026 Digi International Inc.

FILESEXTRAPATHS:prepend := "${THISDIR}/${BPN}:"

# Use latest NXP Wi-Fi kernel module
SRC_URI = "${MRVL_SRC};branch=${SRCBRANCH}"
SRCBRANCH = "lf-6.18.20_2.0.0"
SRCREV = "2e481212d262758cbd4d0fc7ea95a2ad5f704bc3"

# The module must be loaded by load_iw612.sh so the Digi-specific interface,
# operating mode, MAC address, power and firmware parameters are applied.
KERNEL_MODULE_AUTOLOAD:remove = "moal"

SRC_URI:append = " \
    file://81-iw612-wifi.rules \
    file://load_iw612.sh \
    file://iw612-init.service \
    file://watch_regdomain.sh \
    file://watch-regdomain.service \
    file://watch-regdomain.timer \
"

do_install:append () {
	install -d ${D}${sysconfdir}/udev/scripts
	install -m 0777 ${UNPACKDIR}/load_iw612.sh ${D}${sysconfdir}/udev/scripts/

	if ${@bb.utils.contains('DISTRO_FEATURES','systemd','true','false',d)}; then
		install -d ${D}${systemd_system_unitdir}
		install -m 0644 ${UNPACKDIR}/watch-regdomain.service ${D}${systemd_system_unitdir}/watch-regdomain.service
		install -m 0644 ${UNPACKDIR}/watch-regdomain.timer ${D}${systemd_system_unitdir}/watch-regdomain.timer
		install -m 0644 ${UNPACKDIR}/iw612-init.service ${D}${systemd_system_unitdir}/iw612-init.service
	else
		install -d ${D}${sysconfdir}/udev/rules.d
		install -m 0644 ${UNPACKDIR}/81-iw612-wifi.rules ${D}${sysconfdir}/udev/rules.d/
	fi

	install -d ${D}${sbindir}
	install -m 0755 ${UNPACKDIR}/watch_regdomain.sh ${D}${sbindir}/
}

FILES:${PN}:append = " \
	${sysconfdir}/udev/rules.d \
	${sysconfdir}/udev/scripts \
	${sbindir}/watch_regdomain.sh \
	${systemd_system_unitdir}/watch-regdomain.service \
	${systemd_system_unitdir}/watch-regdomain.timer \
	${systemd_system_unitdir}/iw612-init.service \
"

RDEPENDS:${PN}:append = " firmware-murata-nxp"
