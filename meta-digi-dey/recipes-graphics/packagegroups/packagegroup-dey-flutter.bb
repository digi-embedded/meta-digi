#
# Copyright (C) 2025,2026 Digi International Inc.
#
SUMMARY = "Flutter packagegroup for DEY image"

PACKAGE_ARCH = "${MACHINE_ARCH}"
inherit packagegroup

RDEPENDS:${PN} += " \
    flutter-pi \
    connectcore-demo-example-flutter \
    connectcore-demo-example-flutter-init \
"

RDEPENDS:${PN}:append:imxgpu = " \
    ${IMXGPU_GRAPHICS_PROVIDER} \
"
