# Copyright (C) 2025, 2026, Digi International Inc.

# Select internal or Github imx-system-manager repo
IMX_SYSTEM_MANAGER_URI_STASH = "${DIGI_MTK_GIT}/emp/imx-sm.git;protocol=ssh"
IMX_SYSTEM_MANAGER_URI_GITHUB = "${DIGI_GITHUB_GIT}/imx-sm.git;protocol=https"
IMX_SYSTEM_MANAGER_SRC:dey = "${@oe.utils.conditional('DIGI_INTERNAL_GIT', '1', '${IMX_SYSTEM_MANAGER_URI_STASH}', '${IMX_SYSTEM_MANAGER_URI_GITHUB}', d)}"

SRCBRANCH:dey = "dey-6.0/master"
# # NXP's 'lf-6.18.20-2.0.0' release + patches
SRCREV:dey = "d3d9dd4d20121cd9a9670270cd9962b0ff7ceaa1"

# Disable debug monitor by default
SYSTEM_MANAGER_MONITOR_MODE ??= "0"
