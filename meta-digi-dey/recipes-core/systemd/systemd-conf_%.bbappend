#  Copyright (C) 2019-2026, Digi International Inc.

FILESEXTRAPATHS:prepend := "${THISDIR}/${BPN}:"

SRC_URI:append = " \
    file://system.conf-digi \
"

SRC_URI:append:stm32mpcommon = " \
    file://logind.conf-digi \
"

SRC_URI:append:ccimx9 = " \
    file://logind.conf-digi \
"

SRC_URI:append:ccimx95 = "${@oe.utils.conditional('SMARC', '1', ' \
    file://configure-logind-mca-mode \
    file://mca-logind-config.service \
    file://mca-boot-mode.conf', '', d)}"

RDEPENDS:${PN}:append:ccimx95 = "${@oe.utils.conditional('SMARC', '1', ' mca-tool', '', d)}"

FILES:${PN}:append:ccimx95 = "${@oe.utils.conditional('SMARC', '1', ' \
    ${libexecdir}/configure-logind-mca-mode \
    ${systemd_system_unitdir}/mca-logind-config.service \
    ${systemd_system_unitdir}/systemd-logind.service.d/mca-boot-mode.conf', '', d)}"

do_install:append() {
	install -D -m0644 ${UNPACKDIR}/system.conf-digi ${D}${systemd_unitdir}/system.conf.d/01-${PN}.conf
}

do_install:append:stm32mpcommon() {
	install -D -m0644 ${UNPACKDIR}/logind.conf-digi ${D}${systemd_unitdir}/logind.conf.d/01-${PN}.conf
	sed -i -e 's,##HANDLEPOWERKEY##,${LOGIND_HANDLE_POWER_KEY},g' \
	       -e 's,##HANDLEPOWERKEYLONGPRESS##,${LOGIND_HANDLE_POWER_KEY_LONGPRESS},g' ${D}${systemd_unitdir}/logind.conf.d/01-${PN}.conf
}

do_install:append:ccimx9() {
	install -D -m0644 ${UNPACKDIR}/logind.conf-digi ${D}${systemd_unitdir}/logind.conf.d/01-${PN}.conf
	sed -i -e 's,##HANDLEPOWERKEY##,${LOGIND_HANDLE_POWER_KEY},g' \
	       -e 's,##HANDLEPOWERKEYLONGPRESS##,${LOGIND_HANDLE_POWER_KEY_LONGPRESS},g' ${D}${systemd_unitdir}/logind.conf.d/01-${PN}.conf
}

do_install:append:ccimx95() {
	if [ "${SMARC}" = "1" ]; then
		install -D -m0755 ${UNPACKDIR}/configure-logind-mca-mode ${D}${libexecdir}/configure-logind-mca-mode
		install -D -m0644 ${UNPACKDIR}/mca-logind-config.service ${D}${systemd_system_unitdir}/mca-logind-config.service
		install -D -m0644 ${UNPACKDIR}/mca-boot-mode.conf ${D}${systemd_system_unitdir}/systemd-logind.service.d/mca-boot-mode.conf
	fi
}
