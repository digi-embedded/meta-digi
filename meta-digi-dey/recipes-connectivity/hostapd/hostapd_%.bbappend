# Copyright (C) 2016-2026, Digi International Inc.

FILESEXTRAPATHS:prepend := "${THISDIR}/${BPN}:"

HOSTAPD_AP_IFACE ?= "wlan1"
HOSTAPD_AP_IFACE:ccimx91 = "uap0"
HOSTAPD_AP_IFACE:ccimx93 = "uap0"

SRC_URI:append = " \
    file://0001-AP-Guard-against-survey-list-not-being-initialized.patch \
    file://0002-AP-Keep-channel-survey-over-regulatory-changes.patch \
    file://hostapd_wlan0.conf \
    file://hostapd@.service \
    ${@oe.utils.conditional('HAS_WIFI_VIRTWLANS', 'true', 'file://hostapd_${HOSTAPD_AP_IFACE}.conf', '', d)} \
"

# Patch series from Murata release
MURATA_COMMON_PATCHES = " \
	file://murata/0001-hostapd-murata-specific-support.patch \
"

SRC_URI:append:stm32mpcommon = " ${MURATA_COMMON_PATCHES}"
SRC_URI:append:ccimx95 = " ${MURATA_COMMON_PATCHES}"

NL80211_KERNEL_DEPENDS = ""
NL80211_KERNEL_DEPENDS:stm32mpcommon = "virtual/kernel:do_shared_workdir"
NL80211_KERNEL_DEPENDS:ccimx95 = "virtual/kernel:do_shared_workdir"
do_configure[depends] += "${NL80211_KERNEL_DEPENDS}"

sync_nl80211_from_kernel() {
	install -m 0644 \
		${STAGING_KERNEL_DIR}/include/uapi/linux/nl80211.h \
		${S}/src/drivers/nl80211_copy.h
}

do_configure:prepend:stm32mpcommon() {
	sync_nl80211_from_kernel
}

do_configure:prepend:ccimx95() {
	sync_nl80211_from_kernel
}

PACKAGE_ARCH:stm32mpcommon = "${MACHINE_ARCH}"
PACKAGE_ARCH:ccimx95 = "${MACHINE_ARCH}"

SYSTEMD_SERVICE:${PN}:append = " hostapd@.service"

do_install:append() {
	# Remove the default hostapd.conf
	rm -f ${D}${sysconfdir}/hostapd.conf

	# Install custom hostapd_IFACE.conf files
	add_hostapd_files

	# Install interface-specific systemd service
	install -m 0644 ${UNPACKDIR}/hostapd@.service ${D}${systemd_unitdir}/system/
	sed -i -e 's,@SBINDIR@,${sbindir},g' -e 's,@SYSCONFDIR@,${sysconfdir},g' ${D}${systemd_unitdir}/system/hostapd@.service

	# Read-only rootfs: actions that substitute postinst script
	# - append the ${DIGI_SOM} string to SSID
	if [ -n "${@bb.utils.contains('IMAGE_FEATURES', 'read-only-rootfs', '1', '', d)}" ]; then
		sed -i -e "s,##MAC##,${DIGI_SOM},g" ${D}${sysconfdir}/hostapd_*.conf
	fi
}

add_hostapd_files() {
	install -m 0644 ${UNPACKDIR}/hostapd_wlan0.conf ${D}${sysconfdir}

	if ${HAS_WIFI_VIRTWLANS}; then
		# Install custom hostapd_IFACE.conf file
		install -m 0644 ${UNPACKDIR}/hostapd_${HOSTAPD_AP_IFACE}.conf ${D}${sysconfdir}
	fi
}

pkg_postinst_ontarget:${PN}() {
	# Exit if there is no wireless hardware available
	if [ ! -e /proc/device-tree/wireless/mac-address ]; then
		exit 0
	fi

	# Append the last two bytes of the wlan0 MAC address to the SSID of the
	# hostAP configuration files

	# Get the last two bytes of the wlan0 MAC address
	MAC="$(dd conv=swab if=/proc/device-tree/wireless/mac-address 2>/dev/null | hexdump | head -n 1 | cut -d ' ' -f 4)"

	find "${sysconfdir}" -type f -name 'hostapd_*.conf' -exec \
		sed -i -e "s,##MAC##,${MAC},g" {} \;

	# Do not autostart hostapd daemon, it will conflict with wpa-supplicant.
	if type update-rc.d >/dev/null 2>/dev/null; then
		# Remove all symlinks in the different runlevels
		update-rc.d -f ${INITSCRIPT_NAME} remove
	fi
}

inherit ${@bb.utils.contains("IMAGE_FEATURES", "read-only-rootfs", "remove-pkg-postinst-ontarget", "", d)}
