# Copyright (C) 2022-2026, Digi International Inc.

FILESEXTRAPATHS:prepend := "${THISDIR}/${BPN}:"

SRC_URI:append:dey = " \
    file://0001-imx8mm-Define-UART1-as-console-for-boot-stage.patch \
    file://0002-imx8mm-Disable-M4-debug-console.patch \
    file://0003-imx8mn-Define-UART1-as-console-for-boot-stage.patch \
    file://0004-imx8mn-Disable-M7-debug-console.patch \
    file://0005-imx8mm-set-BL32_BASE-and-map-high-DRAM-for-ccimx8mm-.patch \
    file://0006-ccimx93-use-UART6-for-the-default-console.patch \
    file://0007-imx93-bring-back-ELE-clock-workaround-for-soc-revisi.patch \
    file://0008-ccimx91-use-UART6-for-the-default-console.patch \
    file://0009-ccimx95-split-GPIO1-lines-for-Linux-and-SM.patch \
    file://0010-ccimx95-reserve-gpio1_15-for-SM-secure-to-handle-WDO.patch \
    file://0011-ccimx95-do-a-full-SoC-shutdown-not-just-of-the-LM.patch \
"

BOOT_TOOLS = "imx-boot-tools"

EXTRA_OEMAKE += "${@oe.utils.conditional('TRUSTFENCE_CONSOLE_DISABLE', '1', 'LOG_LEVEL=0', '', d)}"

# TF-A's makefiles do not track changes to command-line configuration such as
# LOG_LEVEL. Remove previous build output whenever do_compile is re-executed so
# objects built with a different TrustFence console setting are not reused.
do_compile[cleandirs] += "${S}/build"
do_compile:ccimx93[cleandirs] += "${S}/build-A0"

# Build ATF for imx93 SOC revision A0
do_compile:append:ccimx93() {
    oe_runmake SOC_REV_A0=1 BUILD_BASE=build-A0
}

ANNOTATED_NAME_A0 = "${@d.getVar('ANNOTATED_NAME').replace('.bin', '-A0.bin')}"

do_deploy:append:ccimx93() {
    for deploydir in ${DEPLOYDIR} ${DEPLOYDIR}/imx-boot-tools; do
        install -Dm 0644 ${S}/build-A0/${ATF_PLATFORM}/${OUTPUT_FOLDER}/bl31.bin $deploydir/${ANNOTATED_NAME_A0}
    done
}
