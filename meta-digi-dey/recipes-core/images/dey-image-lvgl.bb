#
# Copyright (C) 2023-2026, Digi International Inc.
#
require dey-image-graphical.inc

DESCRIPTION = "DEY image with LVGL graphical libraries"

GRAPHICAL_CORE = "lvgl"

# On the ccimx6ul, the only supported LVGL backend is fbdev, so there is no
# need for a weston desktop environment.
MACHINE_DISTRO_FEATURES_REMOVE:ccimx6ul = "wayland"

# Remove GRAPHICAL_BACKEND suffix (-xwayland) from ccimx6ul image names
DEFAULT_IMAGE_BASENAME:ccimx6ul = "dey-image-${GRAPHICAL_CORE}"
