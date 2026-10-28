#!/bin/sh
# SPDX-License-Identifier: GPL-2.0-only
#
# Copyright (C) 2026 Digi International Inc.
#
# Description:
#   Generate a hybrid AHAB PKI tree with classic and PQC keys using SPSDK.
#
#   Positional argument:
#      PKI directory: location of the tree to create or reuse.
#

die() {
	printf '[ERROR] %s\n' "$*" >&2
	exit 1
}

[ "$#" -eq 1 ] || die "Usage: $(basename "$0") <PKI directory>"
PKI_DIR=$1

# Make newly generated private keys readable only by their owner.
umask 077

# Avoid parallel execution of this script
unset LOCK_HELD
SINGLE_PROCESS_LOCK="/tmp/trustfence-gen-pki.lock.d"
cleanup_and_exit() {
	[ -n "${LOCK_HELD}" ] && rmdir -- "${SINGLE_PROCESS_LOCK}" 2>/dev/null || true
}
trap 'cleanup_and_exit' EXIT
trap 'exit 1' INT TERM
while ! mkdir "${SINGLE_PROCESS_LOCK}" > /dev/null 2>&1; do
	sleep 1
done
LOCK_HELD="true"

[ -d "${PKI_DIR}" ] || mkdir -p -- "${PKI_DIR}" || die "Cannot create PKI directory: ${PKI_DIR}"

check_pki_tree() {
	for key_index in 0 1 2 3; do
		set -- "${PKI_DIR}"/classic/keys/SRK"${key_index}"_*_key.pub \
			"${PKI_DIR}"/classic/keys/SRK"${key_index}"_*_key.pem \
			"${PKI_DIR}"/pqc/keys/SRK"${key_index}"_*_key.pub.pem \
			"${PKI_DIR}"/pqc/keys/SRK"${key_index}"_*_key.pem
		[ "$#" -eq 4 ] && [ -f "$1" ] && [ -f "$2" ] && [ -f "$3" ] && [ -f "$4" ] || return 1
	done
}

if check_pki_tree; then
	printf 'Using existing PKI tree: %s\n' "${PKI_DIR}"
	exit 0
fi

# Do not overwrite keys from an incomplete hybrid or flat PKI tree.
for tree in "${PKI_DIR}"/crts "${PKI_DIR}"/classic "${PKI_DIR}"/pqc; do
	if [ -e "${tree}" ] || [ -h "${tree}" ]; then
		die "Inconsistent PKI tree: ${PKI_DIR}"
	fi
done

command -v nxpcrypto >/dev/null 2>&1 || die "nxpcrypto is required (install SPSDK)"

nxpcrypto pki-tree ahab \
	-k secp521r1 -o "${PKI_DIR}/classic" \
	-e pem -n 4 || die "Cannot generate classic PKI tree"
nxpcrypto pki-tree ahab-pqc \
	-k mldsa65 -o "${PKI_DIR}/pqc" \
	-e pem -n 4 || die "Cannot generate PQC PKI tree"

check_pki_tree || die "Incomplete PKI tree: ${PKI_DIR}"
printf 'PKI tree ready: %s\n' "${PKI_DIR}"
