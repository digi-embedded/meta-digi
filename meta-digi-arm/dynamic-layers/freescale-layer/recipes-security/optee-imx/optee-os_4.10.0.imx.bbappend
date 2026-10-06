# Copyright (C) 2024-2026, Digi International Inc.
FILESEXTRAPATHS:prepend := "${THISDIR}/${BPN}:"

SRC_URI += "file://environment.d-optee-sdk.sh"

SRC_URI:append:dey = " \
    file://0001-plat-imx-add-support-for-ConnectCore-8M-Mini.patch \
    file://0002-core-imx-support-ccimx91-dvk.patch \
    file://0003-core-imx-support-ccimx93-dvk.patch \
    file://0004-core-imx-support-ccimx95-dvk.patch \
    file://0005-ccimx95-configure-console-on-LPUART1.patch \
    file://0006-core-ccimx9-enable-AES_HUK-trusted-application.patch \
    file://0007-plat-imx-add-MMU-check-in-plat_console_init-when-ena.patch \
"

OPTEEMACHINE:ccimx8mm = "imx-ccimx8mmdvk"
OPTEEMACHINE:ccimx91 = "imx-ccimx91dvk"
OPTEEMACHINE:ccimx93 = "imx-ccimx93dvk"
OPTEEMACHINE:ccimx95 = "imx-ccimx95dvk"

do_compile:append:ccimx93 () {
    oe_runmake -C ${S} PLATFORM=imx-${PLATFORM_FLAVOR}_a0 O=${B}-A0
}
do_compile:ccimx93[cleandirs] += "${B}-A0"

do_deploy:append:ccimx93 () {
    cp ${B}-A0/core/tee-raw.bin ${DEPLOYDIR}/tee.${PLATFORM_FLAVOR}_a0.bin
}

OPTEE_KEY_PATH ??= "${S}/keys/default.pem"
OPTEE_TA_SIGNING_DIR = "/sysroot-only/optee-ta-signing"

do_install:append() {
    mkdir -p ${D}/environment-setup.d
    sed -e "s,#OPTEE_ARCH#,${OPTEE_ARCH},g" ${UNPACKDIR}/environment.d-optee-sdk.sh >${D}/environment-setup.d/optee-sdk.sh

    install -d ${D}${OPTEE_TA_SIGNING_DIR}

    # install signing script
    install -m 0755 \
        ${S}/scripts/sign_encrypt.py \
        ${D}${OPTEE_TA_SIGNING_DIR}/sign_encrypt.py

    # install signing key
    install -m 0600 \
        ${OPTEE_KEY_PATH} \
        ${D}${OPTEE_TA_SIGNING_DIR}/default.pem
}

# Add Optee sign key
EXTRA_OEMAKE:append = " TA_SIGN_KEY=${OPTEE_KEY_PATH}"

FILES:${PN}-staticdev += "/environment-setup.d/"
INSANE_SKIP:${PN}-staticdev += "buildpaths"
