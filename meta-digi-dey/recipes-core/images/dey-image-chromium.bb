# Copyright (C) 2025,2026, Digi International Inc.

require recipes-core/images/dey-image-graphical.inc

DESCRIPTION = "DEY image with chromium browser"

GRAPHICAL_CORE = "chromium"

IMAGE_INSTALL:append:ccimx95 = " packagegroup-imx-ml"

COMPATIBLE_MACHINE = "(ccimx95)"
