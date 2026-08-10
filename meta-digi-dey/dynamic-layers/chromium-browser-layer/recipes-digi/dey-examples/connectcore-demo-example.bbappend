# Copyright (C) 2025,2026, Digi International Inc.

FILESEXTRAPATHS:prepend := "${THISDIR}/connectcore-demo-example:"

SRC_URI += "file://connectcore-demo-example-chromium.service"

do_install:append() {
    # Install the chromium systemd unit
    if ${@bb.utils.contains('DISTRO_FEATURES', 'systemd', 'true', 'false', d)}; then
        install -d ${D}${systemd_system_unitdir}
        install -m 0644 ${UNPACKDIR}/connectcore-demo-example-chromium.service ${D}${systemd_system_unitdir}/
        sed -i -e "s|@WAYLAND_DISPLAY@|${WAYLAND_DISPLAY}|g" \
            ${D}${systemd_system_unitdir}/connectcore-demo-example-chromium.service
    fi
}

PACKAGES =+ "${PN}-chromium"
FILES:${PN}-chromium += "${systemd_system_unitdir}/connectcore-demo-example-chromium.service"
RDEPENDS:${PN}-chromium = "${PN}-multimedia"

SYSTEMD_PACKAGES += "${PN}-chromium"
SYSTEMD_SERVICE:${PN}-chromium = "connectcore-demo-example-chromium.service"
