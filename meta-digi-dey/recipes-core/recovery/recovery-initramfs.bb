# Copyright (C) 2016-2026, Digi International Inc.

SUMMARY = "Recovery initramfs files"
LICENSE = "GPL-2.0-only"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/GPL-2.0-only;md5=801f80980d171dd6425610833a22dbe6"

SRC_URI = "\
    file://recovery-initramfs-init \
    file://automount_block.sh \
    file://automount_mtd.sh \
    file://automount_ubi.sh \
    file://mdev.conf \
    ${@bb.utils.contains('STORAGE_MEDIA', 'mmc', 'file://mount_cryptrootfs.sh', '', d)} \
"

S = "${UNPACKDIR}"

do_install() {
    install -d ${D}${sysconfdir}
    install -m 0755 recovery-initramfs-init ${D}/init
    if [ "${STORAGE_MEDIA}" = "mmc" ]; then
        install -m 0755 mount_cryptrootfs.sh ${D}${sysconfdir}
    fi
    install -d ${D}${base_libdir}/mdev
    install -m 0755 automount_block.sh automount_mtd.sh automount_ubi.sh ${D}${base_libdir}/mdev/
    install -m 0644 mdev.conf ${D}${sysconfdir}
}

# Do not create debug/devel packages
PACKAGES = "${PN}"

FILES:${PN} = "/"

RDEPENDS:${PN}:append = "${@bb.utils.contains('STORAGE_MEDIA', 'mmc', ' cryptsetup', '', d)}"
