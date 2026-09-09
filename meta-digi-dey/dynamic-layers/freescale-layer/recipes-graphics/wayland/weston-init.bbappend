# Copyright (C) 2019-2026, Digi International Inc.

FILESEXTRAPATHS:prepend := "${THISDIR}/${PN}:"
WESTON_BACKGROUND_PNG ?= "${UNPACKDIR}/background.png"

SRC_URI += " \
    file://background.png \
"

# DEY customizations
do_install:append() {
    install -d ${D}${datadir}/weston/backgrounds
    install -Dm0644 "${WESTON_BACKGROUND_PNG}" ${D}${datadir}/weston/backgrounds/background.png

    # Custom background
    sed -i -e "/^\[shell\]/a background-type=scale-crop" ${D}${sysconfdir}/xdg/weston/weston.ini
    sed -i -e "/^\[shell\]/a background-image=${datadir}/weston/backgrounds/background.png" ${D}${sysconfdir}/xdg/weston/weston.ini

    # Allow weston to start without connected displays
    sed -i -e "/^\[core\]/a require-outputs=none" ${D}${sysconfdir}/xdg/weston/weston.ini

    # Add weston terminal icon
    printf "\n[launcher]\nicon=${datadir}/weston/terminal.png\npath=${bindir}/weston-terminal\n" >> ${D}${sysconfdir}/xdg/weston/weston.ini

    # Run sysvinit weston as root
    if [ "${VIRTUAL-RUNTIME_init_manager}" != "systemd" ]; then
        update_file "WESTON_USER=weston" "WESTON_USER=root" ${D}/${sysconfdir}/init.d/weston
    fi
}

do_install:append:ccimx93() {
    install -d ${D}${sysconfdir}/default/
    echo "QMLSCENE_DEVICE=softwarecontext" >> ${D}${sysconfdir}/default/weston
}

FILES:${PN} += "${datadir}/weston/backgrounds/background.png"
