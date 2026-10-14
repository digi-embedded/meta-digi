# Copyright (C) 2016-2026, Digi International Inc.

SUMMARY = "MCA firmware management tool"
SECTION = "console/tools"
LICENSE = "CLOSED"

PKGNAME = "mca_tool"

# ARM tarball
SRC_URI:arm = "${DIGI_PKG_SRC}/${PKGNAME}-${PV}-${TUNE_ARCH}.tar.gz;name=arm"
SRC_URI[arm.md5sum] = "67b090f751c09ed8607d0a933ac2a7e4"
SRC_URI[arm.sha256sum] = "3b7364b985641e1b40f2c3deef2a67d2af87abe531788affe81afbe80d593e1f"

# AARCH64 tarball
SRC_URI:aarch64 = "${DIGI_PKG_SRC}/${PKGNAME}-${PV}-${TUNE_ARCH}.tar.gz;name=aarch64"
SRC_URI[aarch64.md5sum] = "3d2b8eff1ad01d8e42c3e7376e91786f"
SRC_URI[aarch64.sha256sum] = "c593968e69af1918fc2d94e175373c33a55ef2b9364a0c2a725820bb4e52940f"

S = "${UNPACKDIR}/${PKGNAME}-${PV}"

inherit bin_package

INSANE_SKIP:${PN} = "already-stripped"

COMPATIBLE_MACHINE = "(ccimx6ul|ccimx8m|ccimx8x|ccmp1|ccimx95)"
