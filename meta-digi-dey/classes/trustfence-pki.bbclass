# Copyright (C) 2026, Digi International Inc.
# TrustFence PKI support for recipes.

TF_PKI_CST_DEPENDS = "trustfence-cst-native"
TF_PKI_CST_DEPENDS:ccimx95 = ""
DEPENDS += "trustfence-sign-tools-native"
DEPENDS += "${@oe.utils.conditional('DEY_SOC_VENDOR', 'NXP', '${TF_PKI_CST_DEPENDS}', '', d)}"
DEPENDS += "${@oe.utils.conditional('DEY_SOC_VENDOR', 'STM', 'trustfence-stm-signtools-native', '', d)}"

# Function to generate a PKI tree
gen_pki_tree() {
	mkdir -p -- "${TRUSTFENCE_KEYS_PATH}" || bbfatal "Cannot create PKI directory"
	if [ "${DEY_SOC_VENDOR}" = "NXP" ]; then
		trustfence-gen-pki.sh "${TRUSTFENCE_KEYS_PATH}"
	elif [ "${DEY_SOC_VENDOR}" = "STM" ]; then
		export CONFIG_SIGN_KEYS_PATH="${TRUSTFENCE_KEYS_PATH}"
		if [ "${TRUSTFENCE_ENCRYPT}" = "1" ]; then
			export CONFIG_FIP_ENCRYPT_KEYNAME="${TRUSTFENCE_FIP_ENCRYPT_KEYNAME}"
			export CONFIG_FSBL_ENCRYPT_KEYNAME="${TRUSTFENCE_FSBL_ENCRYPT_KEYNAME}"
			if [ "${DIGI_SOM}" = "ccmp25" ]; then
				export CONFIG_RPROC_ENCRYPT_KEYNAME="${TRUSTFENCE_RPROC_ENCRYPT_KEYNAME}"
			fi
		fi
		trustfence-gen-pki.sh -p "${DIGI_SOM}"
	fi
}

# Function that generates a PKI tree if there isn't one
check_gen_pki_tree() {
	if [ "${DEY_SOC_VENDOR}" = "NXP" ]; then
		if [ "${TF_HYBRID_PKI}" = "1" ]; then
			# Check hybrid PKI tree
			set -- "${TRUSTFENCE_KEYS_PATH}"/classic/keys/SRK*_key.pub
			if [ "$#" -eq 4 ]; then
				set -- "${TRUSTFENCE_KEYS_PATH}"/pqc/keys/SRK*_key.pub.pem
				[ "$#" -eq 4 ] && return
			fi
		else
			# Check flat (classic) PKI tree
			set -- "${TRUSTFENCE_KEYS_PATH}"/crts/SRK*crt.pem
			[ "$#" -eq 4 ] && return
		fi
		# An incomplete PKI tree is an error.
		for srk_key in "${TRUSTFENCE_KEYS_PATH}"/crts/SRK* \
		               "${TRUSTFENCE_KEYS_PATH}"/classic/keys/SRK* \
		               "${TRUSTFENCE_KEYS_PATH}"/pqc/keys/SRK*; do
			if [ -f "${srk_key}" ]; then
				bbfatal "Inconsistent PKI tree"
			fi
		done
		gen_pki_tree
	elif [ "${DEY_SOC_VENDOR}" = "STM" ]; then
		# The script that generates the PKI tree already checks if
		# there isn't one, so there's nothing to do here but calling it.
		gen_pki_tree
	fi
}

do_trustfence_pki() {
	check_gen_pki_tree
}
do_trustfence_pki[lockfiles] = "/tmp/trustfence-pki.lock"
addtask trustfence_pki after do_prepare_recipe_sysroot before do_configure do_rootfs do_deploy do_swuimage
