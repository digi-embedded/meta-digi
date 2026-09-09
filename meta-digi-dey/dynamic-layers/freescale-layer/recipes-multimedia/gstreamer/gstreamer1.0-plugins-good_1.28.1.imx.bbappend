# Copyright (C) 2026, Digi International Inc.

FILESEXTRAPATHS:prepend := "${THISDIR}/${BPN}:"

SRC_URI:append = " \
    file://0001-vpxdec-simplify-decide-allocation.patch \
"
