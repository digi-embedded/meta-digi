# Copyright (C) 2026, Digi International Inc.

SUMMARY = "Simple Flutter showcase for Digi products"
DESCRIPTION = "A small, self-contained Flutter application that presents a selection of Digi products."
HOMEPAGE = "https://www.digi.com/"

LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

require recipes-digi/dey-examples/dey-examples-src.inc

SRC_URI += " \
    file://flutter-demo-init \
    file://flutter-demo-init.service \
"

S = "${UNPACKDIR}/${BP}"

PUBSPEC_APPNAME = "connectcore_demo_example_flutter"
FLUTTER_APPLICATION_PATH = "connectcore-demo-example-flutter"
FLUTTER_APPLICATION_INSTALL_SUFFIX = "connectcore-demo-example-flutter"

FLUTTER_DEMO_NAME ?= "${PN}"
FLUTTER_MODE ?= "${FLUTTER_APP_RUNTIME_MODES}"

inherit flutter-app update-rc.d systemd

do_install:append() {
	# Install systemd service
	if ${@bb.utils.contains('DISTRO_FEATURES', 'systemd', 'true', 'false', d)}; then
		# Install systemd unit files
		install -d ${D}${systemd_unitdir}/system
		install -m 0644 ${UNPACKDIR}/flutter-demo-init.service ${D}${systemd_unitdir}/system/
		sed -i -e "s,##FLUTTER_DEMO_NAME##,${FLUTTER_DEMO_NAME},g" \
			"${D}${systemd_unitdir}/system/flutter-demo-init.service"
	fi

	# Install wrapper bootscript to launch Flutter demo on boot
	install -d ${D}${sysconfdir}/init.d
	install -m 0755 ${UNPACKDIR}/flutter-demo-init ${D}${sysconfdir}/flutter-demo-init
	ln -sf ${sysconfdir}/flutter-demo-init ${D}${sysconfdir}/init.d/flutter-demo-init
	sed -i -e "s@##FLUTTER_SDK_TAG##@${FLUTTER_SDK_TAG}@g" \
		   -e "s@##FLUTTER_MODE##@${FLUTTER_MODE}@g" \
		   -e "s@##FLUTTER_DEMO_NAME##@${FLUTTER_DEMO_NAME}@g" \
		   "${D}${sysconfdir}/flutter-demo-init"
}

PACKAGES =+ "${PN}-init"
FILES:${PN}-init = " \
    ${sysconfdir}/flutter-demo-init \
    ${sysconfdir}/init.d/flutter-demo-init \
    ${systemd_unitdir}/system/flutter-demo-init.service \
"

INITSCRIPT_PACKAGES += "${PN}-init"
INITSCRIPT_NAME:${PN}-init = "flutter-demo-init"
INITSCRIPT_PARAMS:${PN}-init = "start 99 3 5 . stop 20 0 1 2 6 ."

SYSTEMD_PACKAGES = "${PN}-init"
SYSTEMD_SERVICE:${PN}-init = "flutter-demo-init.service"
