#
# Copyright (C) 2016-2024, Digi International Inc.
#
require dey-image-graphical.inc

#
# Create QT5/6 capable toolchain/SDK
#
inherit qt-version
inherit ${QT_POPULATE_SDK}

DESCRIPTION = "DEY image with QT graphical libraries"

GRAPHICAL_CORE = "qt"

add_cinematicexperience_launcher() {
	if [ -f ${IMAGE_ROOTFS}${sysconfdir}/xdg/weston/weston.ini ]; then
		# autolaunch
		printf "\n[autolaunch]\npath=/usr/bin/cinematic-experience\nwatch=false\n" >> ${IMAGE_ROOTFS}${sysconfdir}/xdg/weston/weston.ini
		if [ -f ${IMAGE_ROOTFS}${datadir}/icons/hicolor/24x24/icon_qt.png ]; then
			# launcher icon
			printf "\n[launcher]\nicon=${datadir}/icons/hicolor/24x24/icon_qt.png\npath=${bindir}/cinematic-experience\n" >> ${IMAGE_ROOTFS}${sysconfdir}/xdg/weston/weston.ini
		fi
	fi
}
ROOTFS_POSTPROCESS_COMMAND:append:imxgpu = " add_cinematicexperience_launcher"
ROOTFS_POSTPROCESS_COMMAND:append:ccmp15 = " add_cinematicexperience_launcher"
ROOTFS_POSTPROCESS_COMMAND:append:ccimx93 = " add_cinematicexperience_launcher"
