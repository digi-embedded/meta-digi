# Copyright (C) 2016-2026, Digi International Inc.

FILESEXTRAPATHS:prepend := "${THISDIR}/${BPN}:"

SRC_URI += " \
    file://10-serial-getty-term-dumb.conf \
"

S = "${UNPACKDIR}"

python __anonymous () {
    if (d.getVar("TRUSTFENCE_CONSOLE_DISABLE") == "1"):
        d.setVar("SERIAL_CONSOLES", "")
}

do_install:append () {
    # Disable ANSI/OSC context sequences on serial consoles. Terminals such as
    # minicom may otherwise display OSC 3008 metadata as regular text.
    install -d ${D}${sysconfdir}/systemd/system/serial-getty@.service.d
    install -m 0644 ${UNPACKDIR}/10-serial-getty-term-dumb.conf \
        ${D}${sysconfdir}/systemd/system/serial-getty@.service.d/
}
