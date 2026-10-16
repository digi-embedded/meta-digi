# Copyright (C) 2026, Digi International Inc.

DEPENDS += "imx-gpu-viv"

EXTRA_OEMAKE += "CPU_TYPE=0 YOCTO_BUILD=1 BUILD_HARD_VFP=1"
