# Copyright (C) 2016-2026, Digi International Inc.

# The nativesdk class clears machine overrides; restore the Digi overrides.
OVERRIDES:append = ":${DIGI_FAMILY}:${DIGI_SOM}"

IMX_OPTEE_SDK_RDEPENDS ?= "${@bb.utils.contains('SDK_MACHINE_FEATURES', 'optee', \
					        'nativesdk-optee-os-tadevkit nativesdk-python3-cryptography nativesdk-python3-pyelftools', \
					        '', d)}"

IMX_TRUSTFENCE_SDK_TOOLS ?= " \
    nativesdk-trustfence-cst \
    ${@oe.utils.conditional('TRUSTFENCE_SIGN_MODE', 'AHAB', 'nativesdk-imx-mkimage', '', d)} \
"
IMX_TRUSTFENCE_SDK_TOOLS:ccimx95 = "nativesdk-imx-mkimage"

STM_TRUSTFENCE_SDK_TOOLS ?= " \
    nativesdk-trustfence-stm-signtools \
"

RDEPENDS:${PN} += " \
    nativesdk-trustfence-sign-tools \
    ${@oe.utils.conditional('DEY_SOC_VENDOR', 'NXP', '${IMX_OPTEE_SDK_RDEPENDS} ${IMX_TRUSTFENCE_SDK_TOOLS}', '', d)} \
    ${@oe.utils.conditional('DEY_SOC_VENDOR', 'STM', '${STM_TRUSTFENCE_SDK_TOOLS}', '', d)} \
"
