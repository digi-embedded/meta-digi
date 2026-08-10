# Copyright (C) 2024-2026, Digi International Inc.

FILESEXTRAPATHS:prepend := "${THISDIR}/../common:${THISDIR}/files:"

SRC_URI += " \
    file://scripts/launch_npu_demo.sh \
    file://patches/0001-semantic-segmentation-remove-weston-user-check-from-.patch \
    file://patches/0002-semantic-segmentation-reduce-font-size-for-big-scree.patch \
    file://patches/0003-semantic-segmentation-adapt-sample-for-root-user.patch \
    file://patches/0004-semantic-segmentation-set-camera-preview-to-640x480.patch \
    ${@bb.utils.contains("BBFILE_COLLECTIONS", "x-linux-isp", "file://patches/0005-semantic-segmentation-fix-initialization-issue-with-.patch", "", d)} \
    file://patches/0006-semantic-segmentation-restore-V4L2SRC-pipeline-for-U.patch \
"

do_install:append () {
    # Install the generic launch script.
    install -d ${D}${sysconfdir}/demos/scripts
    install -m 755 ${WORKDIR}/scripts/launch_npu_demo.sh ${D}${sysconfdir}/demos/scripts/
    sed -i -e "s|@WAYLAND_DISPLAY@|${WAYLAND_DISPLAY}|g" \
        ${D}${sysconfdir}/demos/scripts/launch_npu_demo.sh
    # Create launch symlink for the demo.
    ln -sf launch_npu_demo.sh ${D}${sysconfdir}/demos/scripts/launch_npu_demo_semantic_segmentation.sh
}

RDEPENDS:${PN} += " \
    libdrm-tests \
    dcmipp-isp-ctrl \
"

FILES:${PN} += " \
    ${systemd_unitdir}/demos/scripts/* \
"
