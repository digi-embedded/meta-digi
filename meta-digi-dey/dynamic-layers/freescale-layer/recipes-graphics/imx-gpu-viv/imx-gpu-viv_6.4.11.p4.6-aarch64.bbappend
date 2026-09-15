# Copyright (C) 2025-2026, Digi International Inc.

# Include overrides specific to meta-imx
require imx-gpu-viv-6-overrides.inc

# We configure imx-gpu-viv driver as built-in, so there's no need to install
# the module.
RRECOMMENDS:libgal-imx:remove = "kernel-module-imx-gpu-viv"
