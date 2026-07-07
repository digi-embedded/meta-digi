# Copyright (C) 2025,2026, Digi International Inc.

#
# Reuse meta-freescale's weston_14.0.2.imx.bb
#
require recipes-graphics/wayland/weston_14.0.2.imx.bb

#
# We need to get the rest of SRC_URI artifacts from meta-freescale, so
# "abuse" COREBASE to get the path to "meta-freescale"
#
FILESEXTRAPATHS:prepend := "${COREBASE}/../meta-freescale/recipes-graphics/wayland/weston:"

SRC_URI[sha256sum] = "58c6186d29a5d2f0be0dec4882af71cc190a11da803f6ed1bf0b2c74120da973"

PACKAGECONFIG ??= "${@bb.utils.contains('DISTRO_FEATURES', 'wayland', 'kms wayland egl clients', '', d)} \
                   ${@bb.utils.contains('DISTRO_FEATURES', 'x11 wayland', 'xwayland', '', d)} \
                   ${@bb.utils.filter('DISTRO_FEATURES', 'systemd vulkan x11', d)} \
                   ${@bb.utils.contains_any('DISTRO_FEATURES', 'wayland x11', '', 'headless', d)} \
                   image-jpeg \
                   screenshare \
                   shell-desktop \
                   shell-fullscreen \
                   shell-ivi \
                   shell-kiosk \
                   "

# VA-API desktop recorder
PACKAGECONFIG[vaapi] = "-Ddeprecated-backend-drm-screencast-vaapi=true,-Ddeprecated-backend-drm-screencast-vaapi=false,libva"
# Weston with Vulkan support
PACKAGECONFIG[vulkan] = "-Drenderer-vulkan=true,-Drenderer-vulkan=false,glslang-native vulkan-loader vulkan-headers"
# Weston with screen-share support
PACKAGECONFIG[screenshare] = "-Ddeprecated-screenshare=true,-Ddeprecated-screenshare=false"
# Fullscreen shell
PACKAGECONFIG[shell-fullscreen] = "-Ddeprecated-shell-fullscreen=true,-Ddeprecated-shell-fullscreen=false"
# Lua shell
PACKAGECONFIG[shell-lua] = "-Dshell-lua=true,-Dshell-lua=false,lua"
# Perfetto performance analysis support
PACKAGECONFIG[perfetto] = "-Dperfetto=true,-Dperfetto=false,libperfetto"

SRCBRANCH = "weston-imx-15.0.1"
SRCREV = "82cf0ec8f3853e2cb754637da957dcd537c08be9"

SRC_URI:remove = " \
    file://0001-libweston-backend-drm-meson.build-allow-libdisplay-i.patch \
"

PACKAGECONFIG_IMX_REMOVALS ?= "vulkan wayland x11"
PACKAGECONFIG_G2D              ??= ""
PACKAGECONFIG_G2D:imxgpu2d     ??= "imxg2d"
PACKAGECONFIG_G2D:mx93-nxp-bsp ??= "imxg2d"
