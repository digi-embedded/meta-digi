# Copyright (C) 2026, Digi International Inc.

# NXP enables swpdm support for mx8-nxp-bsp, even though it's only available
# for i.MX8M platforms. This pulls in imx-sw-pdm, which is now built from
# source with clang instead of gcc. Remove this in the ccimx8x to avoid the
# spurious clang/llvm dependency.
PACKAGECONFIG_SWPDM:ccimx8x = ""
