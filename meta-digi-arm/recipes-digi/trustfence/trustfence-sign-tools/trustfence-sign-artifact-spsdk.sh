#!/bin/sh
# SPDX-License-Identifier: GPL-2.0-only
#
# Copyright (C) 2026 Digi International Inc.
#
# Description:
#   Sign a FIT image in an AHAB container using SPSDK.
#
#   The following environment variables control signing:
#      CONFIG_SIGN_KEYS_PATH: (mandatory) path to the hybrid AHAB PKI tree.
#      CONFIG_KEY_INDEX: (optional) key index to use. Default is 0.
#      SRK_REVOKE_MASK: (optional) bitmask of revoked SRKs. Default is 0x00.
#

die() {
	printf '[ERROR] %s\n' "$*" >&2
	exit 1
}

# Avoid parallel execution of this script
unset TMP_AHAB_SIGN_CONF LOCK_HELD
SINGLE_PROCESS_LOCK="/tmp/trustfence-sign-artifact-spsdk.lock.d"
cleanup_and_exit() {
	[ -z "${TMP_AHAB_SIGN_CONF}" ] || rm -f -- "${TMP_AHAB_SIGN_CONF}"
	[ -n "${LOCK_HELD}" ] && rmdir -- "${SINGLE_PROCESS_LOCK}" 2>/dev/null || true
}
trap 'cleanup_and_exit' EXIT
trap 'exit 1' INT TERM
while ! mkdir "${SINGLE_PROCESS_LOCK}" > /dev/null 2>&1; do
	sleep 1
done
LOCK_HELD="true"

SCRIPT_NAME="$(basename "${0}")"
SCRIPT_DIR="$(cd "$(dirname "${0}")" && pwd)"

# Defaults for optional parameters
CONFIG_KEY_INDEX="${CONFIG_KEY_INDEX:-0}"
SRK_REVOKE_MASK="${SRK_REVOKE_MASK:-0x00}"

CLASSIC_KEY_DIR="${CONFIG_SIGN_KEYS_PATH}/classic/keys"
PQC_KEY_DIR="${CONFIG_SIGN_KEYS_PATH}/pqc/keys"
AHAB_SIGN_TEMPLATE="${SCRIPT_DIR}/spsdk/ahab_fit_sign_template.yaml"

#
# Sanity checks
#
[ "${#}" != "2" ] && die "Usage: ${SCRIPT_NAME} <input-fitimage> <output-signed-fitimage>"
[ -z "${CONFIG_SIGN_KEYS_PATH}" ] && die "Undefined CONFIG_SIGN_KEYS_PATH"
[ -d "${CLASSIC_KEY_DIR}" ] || die "Classic PKI key directory not found: ${CLASSIC_KEY_DIR}"
[ -d "${PQC_KEY_DIR}" ] || die "PQC PKI key directory not found: ${PQC_KEY_DIR}"
[ -r "${AHAB_SIGN_TEMPLATE}" ] || die "Missing signing template: ${AHAB_SIGN_TEMPLATE}"
# Key index within supported range
printf '%s\n' "${CONFIG_KEY_INDEX}" | grep -qs '^[0-3]$' || die "Invalid CONFIG_KEY_INDEX: ${CONFIG_KEY_INDEX} (expected 0 to 3)"
# SRK with correct format and revoking key 3 not allowed
printf '%s\n' "${SRK_REVOKE_MASK}" | grep -qs '^0x0\?[0-9a-fA-F]$' || die "Invalid SRK_REVOKE_MASK: ${SRK_REVOKE_MASK}"
[ "$((SRK_REVOKE_MASK & 0x8))" -eq 0 ] || die "SRK 3 cannot be revoked"
[ "$((SRK_REVOKE_MASK & (1 << CONFIG_KEY_INDEX)))" -eq 0 ] || die "CONFIG_KEY_INDEX selects a revoked SRK"
# SPSDK required commands
command -v nxpimage >/dev/null 2>&1 || die "nxpimage is required (install spsdk)"

INPUT_FIT="$(readlink -e -- "$1")" || die "Cannot find input FIT image: $1"
OUTPUT_FIT="$(readlink -f -- "$2")" || die "Invalid output path: $2"
[ -f "${INPUT_FIT}" ] || die "Input FIT image is not a regular file: ${INPUT_FIT}"
[ "${INPUT_FIT}" != "${OUTPUT_FIT}" ] || die "Input and output paths must differ"

# Check PKI tree
for key_index in 0 1 2 3; do
	set -- "${CLASSIC_KEY_DIR}"/SRK"${key_index}"_*_key.pub \
		"${CLASSIC_KEY_DIR}"/SRK"${key_index}"_*_key.pem \
		"${PQC_KEY_DIR}"/SRK"${key_index}"_*_key.pub.pem \
		"${PQC_KEY_DIR}"/SRK"${key_index}"_*_key.pem
	[ "$#" -eq 4 ] && [ -f "$1" ] && [ -f "$2" ] && [ -f "$3" ] && [ -f "$4" ] ||
		die "Incomplete PKI tree: ${CONFIG_SIGN_KEYS_PATH}"
done

CLASSIC_SIGNER="$(echo "${CLASSIC_KEY_DIR}"/SRK"${CONFIG_KEY_INDEX}"_*_key.pem)"
PQC_SIGNER="$(echo "${PQC_KEY_DIR}"/SRK"${CONFIG_KEY_INDEX}"_*_key.pem)"
CLASSIC_PUB_0="$(echo "${CLASSIC_KEY_DIR}"/SRK0_*_key.pub)"
CLASSIC_PUB_1="$(echo "${CLASSIC_KEY_DIR}"/SRK1_*_key.pub)"
CLASSIC_PUB_2="$(echo "${CLASSIC_KEY_DIR}"/SRK2_*_key.pub)"
CLASSIC_PUB_3="$(echo "${CLASSIC_KEY_DIR}"/SRK3_*_key.pub)"
PQC_PUB_0="$(echo "${PQC_KEY_DIR}"/SRK0_*_key.pub.pem)"
PQC_PUB_1="$(echo "${PQC_KEY_DIR}"/SRK1_*_key.pub.pem)"
PQC_PUB_2="$(echo "${PQC_KEY_DIR}"/SRK2_*_key.pub.pem)"
PQC_PUB_3="$(echo "${PQC_KEY_DIR}"/SRK3_*_key.pub.pem)"

TMP_AHAB_SIGN_CONF="$(mktemp -t ahab_fit_sign_conf.XXXXXX.yaml)"
sed \
	-e "s|@OUTPUT@|'${OUTPUT_FIT}'|g" \
	-e "s|@KEY_INDEX@|${CONFIG_KEY_INDEX}|g" \
	-e "s|@REVOKE_MASK@|'${SRK_REVOKE_MASK}'|g" \
	-e "s|@CLASSIC_SIGNER@|'${CLASSIC_SIGNER}'|g" \
	-e "s|@PQC_SIGNER@|'${PQC_SIGNER}'|g" \
	-e "s|@FIT_IMAGE@|'${INPUT_FIT}'|g" \
	-e "s|@CLASSIC_PUB_0@|'${CLASSIC_PUB_0}'|g" \
	-e "s|@CLASSIC_PUB_1@|'${CLASSIC_PUB_1}'|g" \
	-e "s|@CLASSIC_PUB_2@|'${CLASSIC_PUB_2}'|g" \
	-e "s|@CLASSIC_PUB_3@|'${CLASSIC_PUB_3}'|g" \
	-e "s|@PQC_PUB_0@|'${PQC_PUB_0}'|g" \
	-e "s|@PQC_PUB_1@|'${PQC_PUB_1}'|g" \
	-e "s|@PQC_PUB_2@|'${PQC_PUB_2}'|g" \
	-e "s|@PQC_PUB_3@|'${PQC_PUB_3}'|g" \
	"${AHAB_SIGN_TEMPLATE}" > "${TMP_AHAB_SIGN_CONF}" || die "Cannot prepare signing configuration"

nxpimage ahab export -c "${TMP_AHAB_SIGN_CONF}" --no-fuse-scripts || die "SPSDK signing failed"
[ -s "${OUTPUT_FIT}" ] || die "SPSDK did not create a signed image"
printf 'Signed image ready: %s\n' "${OUTPUT_FIT}"
