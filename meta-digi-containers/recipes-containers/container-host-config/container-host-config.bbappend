FILESEXTRAPATHS:prepend := "${THISDIR}/files:"
SRC_URI:append = " file://browser-media.conf"

do_install:append() {
    install -d ${D}${nonarch_libdir}/tmpfiles.d
    install -m 0644 ${UNPACKDIR}/browser-media.conf ${D}${nonarch_libdir}/tmpfiles.d/
    if [ -f ${D}${sysconfdir}/containers/storage.conf ]; then
        sed -i 's|^driver = ".*"|driver = "overlay"|' \
            ${D}${sysconfdir}/containers/storage.conf
        sed -i 's|^graphroot = ".*"|graphroot = "${CC_CONTAINER_PATH}/installed/podman"|' \
            ${D}${sysconfdir}/containers/storage.conf
    fi
}

FILES:${PN}:append = " ${nonarch_libdir}/tmpfiles.d/browser-media.conf"
