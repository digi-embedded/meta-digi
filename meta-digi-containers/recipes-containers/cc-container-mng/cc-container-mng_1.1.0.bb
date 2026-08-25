# Copyright (C) 2026, Digi International Inc.

SUMMARY = "Digi ConnectCore Container Manager daemon and CLI"
DESCRIPTION = "Local daemon and CLI to manage Podman/LXC container lifecycle on ConnectCore devices."
HOMEPAGE = "https://github.com/digi-embedded/cc-container-mng"
SECTION = "base"

LICENSE = "CLOSED"
LIC_FILES_CHKSUM = "file://LICENSE;md5=266029e5b51b2fa808364134ee8ec673"

PV = "1.1.0"

SRC_URI = " \
    ${DIGI_PKG_SRC}/${BP}.tar.gz;name=archive \
    file://cc-containerd.service \
    file://cc-containerd-shutdown.service \
"
SRC_URI[archive.md5sum] = "4248a6a78ef31d7afcb79bc5b20ad2d2"
SRC_URI[archive.sha256sum] = "c360e4f5803d0f35d363cfa28e0c2691f17287728ec4e2be623695984c89630e"

require ${BPN}-crates.inc

S = "${UNPACKDIR}/${BP}"

inherit cargo cargo-update-recipe-crates systemd

SYSTEMD_SERVICE:${PN} = "cc-containerd.service cc-containerd-shutdown.service"
SYSTEMD_AUTO_ENABLE ?= "enable"

RDEPENDS:${PN}:append = " \
    cccs-daemon \
    lxc \
    podman \
"

do_install:append() {
    install -d ${D}${systemd_system_unitdir}
    install -m 0644 ${UNPACKDIR}/cc-containerd.service ${D}${systemd_system_unitdir}/cc-containerd.service
    install -m 0644 ${UNPACKDIR}/cc-containerd-shutdown.service ${D}${systemd_system_unitdir}/cc-containerd-shutdown.service

    install -d ${D}${sysconfdir}
    install -m 0644 ${S}/cc-container-mng.conf ${D}${sysconfdir}/cc-container-mng.conf

    sed -i \
        -e "s|\"/opt/cc-container|\"${CC_CONTAINER_PATH}|g" \
        ${D}${sysconfdir}/cc-container-mng.conf
}

FILES:${PN}:append = " \
    ${systemd_system_unitdir}/cc-containerd.service \
    ${systemd_system_unitdir}/cc-containerd-shutdown.service \
    ${sysconfdir}/cc-container-mng.conf \
"

CONFFILES:${PN} += "${sysconfdir}/cc-container-mng.conf"
