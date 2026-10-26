# Copyright (C) 2022-2026, Digi International Inc.

# Deferred inheritance runs before trustfence.bbclass clears the artifact flag when signing is disabled, so check both variables here.
inherit_defer ${@'trustfence-pki' if d.getVar('TRUSTFENCE_SIGN') == '1' and d.getVar('TRUSTFENCE_SIGN_ARTIFACTS') == '1' else ''}

TF_SIGN_FIT_SPSDK = "0"
TF_SIGN_FIT_SPSDK:ccimx95 = "1"

trustfence_sign_discrete() {
	# Sign/encrypt the kernel images
	for type in ${KERNEL_IMAGETYPES}; do
		KERNEL_IMAGE="${type}-${KERNEL_IMAGE_NAME}.bin"
		if [ "${type}" = "Image.gz" ]; then
			# Sign the uncompressed Image
			KERNEL_IMAGE=${WORKDIR}/build/arch/arm64/boot/Image
		fi

		TMP_KERNEL_IMAGE_SIGNED="$(mktemp ${KERNEL_IMAGE}-signed.XXXXXX)"
		trustfence-sign-artifact.sh -p "${DIGI_SOM}" -l "${KERNEL_IMAGE}" "${TMP_KERNEL_IMAGE_SIGNED}"

		if [ "${type}" = "Image.gz" ]; then
			# Compress the signed Image and restore the original filename
			gzip "${TMP_KERNEL_IMAGE_SIGNED}"
			mv "${TMP_KERNEL_IMAGE_SIGNED}.gz" "${TMP_KERNEL_IMAGE_SIGNED}"
			KERNEL_IMAGE="${type}-${KERNEL_IMAGE_NAME}.bin"
		fi

		mv "${TMP_KERNEL_IMAGE_SIGNED}" "${KERNEL_IMAGE}"
	done

	# Sign/encrypt the device tree blobs
	for DTB in ${KERNEL_DEVICETREE}; do
		DTB=`normalize_dtb "${DTB}"`
		DTB_EXT=${DTB##*.}
		DTB_BASE_NAME=`basename ${DTB} ."${DTB_EXT}"`
		DTB_IMAGE="${DTB_BASE_NAME}.${DTB_EXT}"

		TMP_DTB_IMAGE_SIGNED="$(mktemp ${DTB_IMAGE}-signed.XXXXXX)"
		if [ "${DTB_EXT}" = "dtbo" ]; then
			trustfence-sign-artifact.sh -p "${DIGI_SOM}" -o "${DTB_IMAGE}" "${TMP_DTB_IMAGE_SIGNED}"
		else
			trustfence-sign-artifact.sh -p "${DIGI_SOM}" -d "${DTB_IMAGE}" "${TMP_DTB_IMAGE_SIGNED}"
		fi
		mv "${TMP_DTB_IMAGE_SIGNED}" "${DTB_IMAGE}"
	done
}

trustfence_sign_fitimage() {
	# FIT signing from linux-dey-fitimage
	if [ "${TRUSTFENCE_SIGN_FIT_NXP}" = "1" ] ||
	   [ "${TRUSTFENCE_SIGN_FIT_STM}" = "1" ]; then
		KERNEL_IMAGE="fitImage"
		TMP_KERNEL_IMAGE_SIGNED="$(mktemp ${KERNEL_IMAGE}-signed.XXXXXX)"
		set -- "${KERNEL_IMAGE}" "${TMP_KERNEL_IMAGE_SIGNED}"
		if [ "${TF_SIGN_FIT_SPSDK}" != "1" ]; then
			set -- -p "${DIGI_SOM}" -l "$@"
		fi
		trustfence-sign-artifact.sh "$@"
		mv "${TMP_KERNEL_IMAGE_SIGNED}" "${KERNEL_IMAGE}"
	fi
}

trustfence_sign() {
	# Set environment variables for trustfence configuration
	export CONFIG_SIGN_KEYS_PATH="${TRUSTFENCE_KEYS_PATH}"
	[ -n "${TRUSTFENCE_KEY_INDEX}" ] && export CONFIG_KEY_INDEX="${TRUSTFENCE_KEY_INDEX}"
	[ -n "${TRUSTFENCE_SRK_REVOKE_MASK}" ] && export SRK_REVOKE_MASK="${TRUSTFENCE_SRK_REVOKE_MASK}"
	[ "${TRUSTFENCE_ENCRYPT}" = "1" ] && export CONFIG_DEK_PATH="${TRUSTFENCE_KEYS_PATH}/${TRUSTFENCE_DEK_ENCRYPT_KEYNAME}"

	if [ "${PN}" = "linux-dey" ] &&
	   [ "${TRUSTFENCE_SIGN_FIT_NXP}" != "1" ]; then
		trustfence_sign_discrete
	elif [ "${PN}" = "linux-dey-fitimage" ]; then
		trustfence_sign_fitimage
	fi
}

trustfence_sign[dirs] = "${DEPLOYDIR}"

do_deploy[postfuncs] += "${@oe.utils.vartrue('TRUSTFENCE_SIGN_ARTIFACTS', 'trustfence_sign', '', d)}"
do_deploy[vardeps] += " \
    TRUSTFENCE_KEYS_PATH \
    TRUSTFENCE_KEY_INDEX \
    TRUSTFENCE_SRK_REVOKE_MASK \
    TRUSTFENCE_ENCRYPT \
"
