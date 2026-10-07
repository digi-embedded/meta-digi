# Copyright (C) 2025,2026 Digi International Inc.

# Select internal or Github imx-oei repo
IMX_OEI_URI_STASH = "${DIGI_MTK_GIT}/emp/imx-oei.git;protocol=ssh"
IMX_OEI_URI_GITHUB = "${DIGI_GITHUB_GIT}/imx-oei.git;protocol=https"
IMX_OEI_SRC:dey = "${@oe.utils.conditional('DIGI_INTERNAL_GIT', '1', '${IMX_OEI_URI_STASH}', '${IMX_OEI_URI_GITHUB}', d)}"

SRCBRANCH:dey = "dey-6.0/master"
# NXP's 'lf-6.18.20-2.0.0' release + patches
SRCREV:dey = "f3f7b02bdfbf4632dfacd69aea20eacc6c183040"

OEI_DEBUG:dey = "${@oe.utils.conditional('TRUSTFENCE_CONSOLE_DISABLE', '1', '0', '1', d)}"

EXTRA_OEMAKE:append:ccimx95 = "${@oe.utils.conditional('OEI_DDR_CONFIG', '', ' DDR_DYNAMIC_INIT=1', '', d)}"
