# Copyright (C) 2026, Digi International Inc.

SUMMARY = "Recipe to build Digi Container Packages (DCP) in LXC and Podman/Docker variants"
LICENSE = "MIT"

require dey-image-dcp-artifact.inc
require dey-image-dcp-fragments.inc
require dey-image-dcp-lxc.inc
require dey-image-dcp-podman.inc

inherit core-image image-container image-oci

# Use the DCP creation time for the OCI image timestamp
SOURCE_DATE_EPOCH = "${@int(time.time())}"

########################
# Image base settings
########################
IMAGE_FEATURES = ""
IMAGE_FSTYPES = "tar.xz oci"
IMAGE_LINGUAS = "en-us"
NO_RECOMMENDATIONS = "1"

########################
# Container profile
########################
# Select the profile in local.conf (e.g. DCP_NAME = "lvgl-demo",
# "webkit-demo", "chromium-demo" or "flutter-demo"). Defaults to
# "lvgl-demo" when not set by the build configuration.
DCP_NAME ?= "lvgl-demo"
OVERRIDES:append = ":container-${DCP_NAME}"

########################
# Container runtime knobs
########################
CONTAINER_INIT_MANAGER ?= "/usr/bin/docker-init"
CONTAINER_INIT_SCRIPT ?= "sleep infinity"
CONTAINER_PROFILE_DIR ?= "${CONTAINERS_DIR}/${DCP_NAME}"
CONTAINER_ROOTFS_OVERLAY_DIRS ?= ""
CONTAINER_DEFAULT_ROOTFS_DIR ?= "${CONTAINER_PROFILE_DIR}/rootfs_files"
CONTAINER_ROOTFS_OVERLAY_TARBALLS ?= ""

########################
# Podman output knobs
########################
PODMAN_TAG     ?= "${DCP_NAME}-tag"
PODMAN_OUTPUT_NAME ?= "${DCP_NAME}_podman_${MACHINE}.tar"

########################
# LXC output knobs
########################
CONTAINERS_DIR ?= "${THISDIR}/../../containers"
LXC_FOLDER ?= "/var/lib/lxc"
LXC_OUTPUT_NAME ?= "${DCP_NAME}_lxc_${MACHINE}.tar.gz"
LXC_CONFIG_DIR ?= "${CONTAINER_PROFILE_DIR}/configs_lxc"
LXC_CONFIG_FILE ?= "${LXC_CONFIG_DIR}/config_lxc_${MACHINE}"

########################
# Artifact layout knobs
########################
CONTAINER_ARTIFACT_TEMPLATE_DIR ?= ""
CONTAINER_DEFAULT_ARTIFACT_TEMPLATE_DIR ?= "${CONTAINER_PROFILE_DIR}/artifact"
META_DIGI_REPO_DIR ?= "${THISDIR}/../../.."
CONTAINER_FRIENDLY_NAME ?= "${DCP_NAME}"
CONTAINER_ARTIFACT_VERSION ?= "${DISTRO_VERSION}"
CONTAINER_MAIN_PACKAGE ?= ""
CONTAINER_CREATE_ARGS ?= ""
# Encode the trailing space for shells so create_args remains one token.
CONTAINER_SHELL_PROMPT ?= "${@d.getVar('DCP_NAME').removesuffix('-demo')}-${@d.getVar('MACHINE').split('-')[0]}:\w$\040"
CONTAINER_CREATE_ARGS_PODMAN ?= " \
    --privileged \
    --env PS1=${CONTAINER_SHELL_PROMPT} \
    --network host \
    --tmpfs /run:rw,nosuid,nodev,mode=0755 \
    --tmpfs /dev/shm:rw,nosuid,nodev,mode=1777 \
    --volume /run/udev:/run/udev:ro \
    --tty \
"
CONTAINER_FIRMWARE_VERSIONS ?= ""
CONTAINER_DEVICE_TYPES_JSON ?= "[\"${MACHINE}\"]"
CONTAINER_ARTIFACT_DESCRIPTION ?= ""
CONTAINER_ARTIFACT_BUILD_ID ?= ""
CONTAINER_ARTIFACT_LABELS_JSON ?= "{}"
# monitor and (auto/re)start configuration
CONTAINER_AUTOSTART ?= "true"
CONTAINER_MONITOR ?= "true"
CONTAINER_DRM_ENABLED ?= "true"
CONTAINER_DRM_STATS_SAMPLE_INTERVAL ?= "30"
CONTAINER_DRM_STATS_LIST_OF_METRICS ?= "[\"uptime\", \"cpu\", \"mem\", \"net/rx\", \"net/tx\", \"disk/read\", \"disk/write\"]"
CONTAINER_RESTART_ENABLED ?= "true"
CONTAINER_RESTART_MAX_RETRIES ?= "3"
CONTAINER_RESTART_WINDOW ?= "60"
CONTAINER_RESTART_RETRY_DELAY ?= "3"

########################
# Container image behavior
########################
VIRTUAL-RUNTIME_init_manager = ""
VIRTUAL-RUNTIME_initscripts = ""
IMAGE_CONTAINER_NO_DUMMY = "1"

########################
# OCI metadata mapping
########################
OCI_IMAGE_TAG ?= "${PODMAN_TAG}"
OCI_IMAGE_TAG_SAFE = "${@d.getVar('OCI_IMAGE_TAG').replace(':', '_')}"
OCI_IMAGE_ENTRYPOINT = "${CONTAINER_INIT_MANAGER}"
OCI_IMAGE_ENTRYPOINT_ARGS = "${CONTAINER_INIT_SCRIPT}"

########################
# Base packages
########################
IMAGE_INSTALL = " \
    base-files \
    base-passwd \
    busybox \
    netbase \
    tini \
"

########################
# Container type customizations LVGL
########################
CONTAINER_INIT_SCRIPT:container-lvgl-demo = "/start-lvgl-demo.sh"
CONTAINER_FRIENDLY_NAME:container-lvgl-demo = "LVGL Demo"
CONTAINER_MAIN_PACKAGE:container-lvgl-demo = "lvgl-demo"
IMAGE_INSTALL:append:container-lvgl-demo = " \
    lvgl-demo \
    weston \
    weston-init \
"

DISTRO_FEATURES:remove:container-lvgl-demo = " wayland"

########################
# Container type customizations webkit
########################
CONTAINER_INIT_SCRIPT:container-webkit-demo = "/start-webkit-demo.sh"
CONTAINER_FRIENDLY_NAME:container-webkit-demo = "WebKit Demo"
CONTAINER_CREATE_ARGS_PODMAN:append:container-webkit-demo = " \
    --volume /run/systemd/system:/run/systemd/system:ro \
    --volume /etc/buildinfo:/etc/buildinfo:ro \
    --volume /etc/version:/etc/version:ro \
    --volume /mnt:/mnt:rslave \
    --volume /run/media:/run/media:rslave \
    --volume /etc/asound.conf:/etc/asound.conf:ro \
    --volume /run/pulse:/run/pulse \
    --volume /run/dbus/system_bus_socket:/run/dbus/system_bus_socket \
    --volume /dev/log:/dev/log \
    --volume /run/systemd/journal:/run/systemd/journal \
    --volume /etc/fw_env.config:/etc/fw_env.config:ro \
    --env PULSE_SERVER=unix:/run/pulse/native \
"
IMAGE_INSTALL:append:container-webkit-demo = " \
    adwaita-icon-theme-symbolic \
    alsa-utils \
    bluez5 \
    cccs-gs-demo \
    connectcore-demo-example \
    dbus \
    fontconfig-utils \
    hicolor-icon-theme \
    iproute2-ip \
    libdrm \
    liberation-fonts \
    libgpiod-tools \
    libinput \
    libubootenv-bin \
    networkmanager-nmcli \
    packagegroup-dey-gstreamer \
    packagegroup-dey-webkit \
    packagegroup-core-weston \
    pulseaudio-server \
    python3-dbus \
    ttf-dejavu-sans \
    ttf-dejavu-sans-mono \
    ttf-dejavu-serif \
    wayland \
    wayland-protocols \
    weston \
    weston-init \
"

IMAGE_INSTALL:append:container-webkit-demo:ccmp25 = " \
    gcnano-userland-multi-binary-stm32mp \
    libgles1-gcnano \
    libopenvg-gcnano \
    libvulkan-driver-gcnano \
    packagegroup-dey-x-linux-ai \
"

########################
# Container type customizations chromium
########################
CONTAINER_INIT_SCRIPT:container-chromium-demo = "/start-chromium-demo.sh"
CONTAINER_MAIN_PACKAGE:container-chromium-demo = "chromium-ozone-wayland"
CONTAINER_CREATE_ARGS_PODMAN:append:container-chromium-demo = " \
    --volume /run/systemd/system:/run/systemd/system:ro \
    --volume /etc/buildinfo:/etc/buildinfo:ro \
    --volume /etc/version:/etc/version:ro \
    --volume /mnt:/mnt:rslave \
    --volume /run/media:/run/media:rslave \
"
# Privileged mode exposes devices, but not the host debugfs mount used by
# neutron_perf.sh.
CONTAINER_CREATE_ARGS_PODMAN:append:container-chromium-demo:ccimx95 = " \
    --volume /sys/kernel/debug:/sys/kernel/debug:ro \
    --volume /etc/resolv.conf:/etc/resolv.conf:ro \
    --volume /etc/asound.conf:/etc/asound.conf:ro \
    --volume /run/pulse:/run/pulse \
    --volume /run/dbus/system_bus_socket:/run/dbus/system_bus_socket \
    --volume /dev/log:/dev/log \
    --volume /run/systemd/journal:/run/systemd/journal \
    --volume /etc/fw_env.config:/etc/fw_env.config:ro \
    --env PULSE_SERVER=unix:/run/pulse/native \
"
IMAGE_INSTALL:append:container-chromium-demo = " \
    adwaita-icon-theme-symbolic \
    alsa-utils \
    bluez5 \
    cccs-gs-demo \
    connectcore-demo-example \
    dbus \
    fontconfig-utils \
    hicolor-icon-theme \
    iproute2-ip \
    libdrm \
    liberation-fonts \
    libgpiod-tools \
    libinput \
    libubootenv-bin \
    networkmanager-nmcli \
    packagegroup-dey-gstreamer \
    packagegroup-core-weston \
    packagegroup-dey-chromium \
    pulseaudio-server \
    python3-dbus \
    qtvirtualkeyboard \
    ttf-dejavu-sans \
    ttf-dejavu-sans-mono \
    ttf-dejavu-serif \
    wayland \
    wayland-protocols \
    weston \
    weston-init \
"

IMAGE_INSTALL:append:container-chromium-demo:ccimx95 = " packagegroup-imx-ml"

########################
# Container type customizations flutter
########################
CONTAINER_INIT_SCRIPT:container-flutter-demo = "/start-flutter-demo.sh"
CONTAINER_FRIENDLY_NAME:container-flutter-demo = "Flutter Demo"
CONTAINER_MAIN_PACKAGE:container-flutter-demo = "connectcore-demo-example-flutter"
IMAGE_INSTALL:append:container-flutter-demo = " \
    liberation-fonts \
    packagegroup-dey-flutter \
"
IMAGE_INSTALL:append:container-flutter-demo:ccmp25 = " \
    gcnano-userland-multi-binary-stm32mp \
    libgles2-gcnano \
"
DISTRO_FEATURES:remove:container-flutter-demo = " wayland"
