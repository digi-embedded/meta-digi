# Copyright (C) 2026, Digi International Inc.
FILESEXTRAPATHS:prepend := "${THISDIR}/${BPN}:"

SRC_URI:append:class-nativesdk = " file://environment.d-optee-sdk.sh"

# nativesdk clears MACHINEOVERRIDES, so the upstream imx-nxp-bsp match would
# otherwise skip this SDK host variant.
COMPATIBLE_MACHINE:class-nativesdk = ""

# The SDK host variant only supplies the environment fragment; the target
# variant builds and packages the TA development kit.
do_compile:class-nativesdk() {
    :
}

do_install:class-nativesdk() {
    install -d ${D}${SDKPATHNATIVE}/environment-setup.d
    install -m 0644 ${UNPACKDIR}/environment.d-optee-sdk.sh ${D}${SDKPATHNATIVE}/environment-setup.d/optee-sdk.sh
}

FILES:${PN}:append:class-nativesdk = " ${SDKPATHNATIVE}/environment-setup.d/optee-sdk.sh"

BBCLASSEXTEND += "nativesdk"
