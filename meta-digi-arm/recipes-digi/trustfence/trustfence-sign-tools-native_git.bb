# Copyright (C) 2023-2026, Digi International Inc.

require trustfence-sign-tools.inc
inherit native

TF_CST_RDEPENDS = "trustfence-cst-native"
TF_CST_RDEPENDS:ccimx95 = ""

RDEPENDS:${PN} = " \
    ${@oe.utils.conditional('DEY_SOC_VENDOR', 'NXP', '${TF_CST_RDEPENDS}', '', d)} \
    ${@oe.utils.conditional('DEY_SOC_VENDOR', 'STM', 'trustfence-stm-signtools-native', '', d)} \
    coreutils-native \
    util-linux-native \
    ${@oe.utils.conditional('TRUSTFENCE_SIGN_MODE', 'AHAB', 'imx-mkimage-native', '', d)} \
"
