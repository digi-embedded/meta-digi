# Copyright (C) 2013-2026, Digi International Inc.

FILESEXTRAPATHS:prepend := "${THISDIR}/${BPN}:"

ALSA_CARD_NAME ?= "max98088audio"
ALSA_CARD_NAME:ccimx6 = "sgtl5000audio"
ALSA_CARD_NAME:ccmp1 = "stm32max98088"
ALSA_CARD_NAME:ccmp2 = "ccmp25dvk"

# Rename and use this asound.conf, if not other layers (NXP) will take preference as they
#  use machine override
SRC_URI:append = " file://digi_asound.conf"

do_install:append() {
	install -m 0644 digi_asound.conf ${D}${sysconfdir}/asound.conf
	sed -i -e "s,##ALSA_CARD_NAME##,${ALSA_CARD_NAME},g" ${D}${sysconfdir}/asound.conf
}

SRC_URI:append:ccimx6 = " \
    file://asound.inline_play.state \
    file://asound.inline.state \
    file://asound.micro_play.state \
    file://asound.micro.state \
    file://asound.play.state \
"

do_install:append:ccimx6() {
	ln -sf asound.micro_play.state ${D}${localstatedir}/lib/alsa/asound.state
}
