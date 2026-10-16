# Adds TrustFence configuration
#
# To use it add the following line to conf/local.conf:
#
# INHERIT += "trustfence"
#
# Inheriting this class enables the following default TrustFence configuration:
#
# * Disabled console
#

TRUSTFENCE_ENABLED = "1"

# Default secure console configuration
TRUSTFENCE_CONSOLE_DISABLE ?= "0"

# Default secure boot configuration
TRUSTFENCE_SIGN ?= "1"
TRUSTFENCE_ENCRYPT ?= "${TF_ENCRYPT}"
TRUSTFENCE_KEYS_PATH ?= "${TOPDIR}/trustfence"
# NXP keys
TRUSTFENCE_DEK_ENCRYPT_KEYNAME ?= "dek.bin"
# STM keys
TRUSTFENCE_FIP_ENCRYPT_KEYNAME ?= "${TF_FIP_ENCRYPT_KEYNAME}"
TRUSTFENCE_FSBL_ENCRYPT_KEYNAME ?= "encryption_key_fsbl.bin"
TRUSTFENCE_RPROC_ENCRYPT_KEYNAME ?= "encryption_key_rproc.bin"

TRUSTFENCE_ENCRYPT_ENVIRONMENT ?= "1"
TRUSTFENCE_SRK_REVOKE_MASK ?= "0x0"
TRUSTFENCE_KEY_INDEX ?= "0"
TRUSTFENCE_SIGN_ARTIFACTS ?= "${TF_SIGN_ARTIFACTS}"
TRUSTFENCE_SIGN_FIT_STM ?= "${TF_SIGN_FIT_STM}"

# Partition encryption configuration
TRUSTFENCE_ENCRYPT_PARTITIONS ?= "${TF_ENCRYPT_PARTITIONS}"
TRUSTFENCE_ENCRYPT_ROOTFS ?= "${TF_ENCRYPT_ROOTFS}"
TRUSTFENCE_FILE_BASED_ENCRYPT ?= "${TF_FILE_BASED_ENCRYPT}"
TRUSTFENCE_FILE_BASED_ENCRYPT_DIR ?= "/mnt/data/private"

# Co-processor settings
TRUSTFENCE_COPRO_ENABLED ?= "1"

# Read-only rootfs
TRUSTFENCE_READ_ONLY_ROOTFS ?= "${@bb.utils.contains("IMAGE_FEATURES", "read-only-rootfs", "1", "0", d)}"

#
# NOTHING TO CUSTOMIZE BELOW THIS LINE
#

# Platform specific defaults
TF_ENCRYPT = "1"
TF_ENCRYPT:ccimx9 = "0"
TF_ENCRYPT:ccmp15 = "0"
TF_ENCRYPT_PARTITIONS = "1"
TF_ENCRYPT_PARTITIONS:ccimx9 = "0"
TF_ENCRYPT_PARTITIONS:ccmp1 = "0"
TF_ENCRYPT_PARTITIONS:ccmp2 = "0"
TF_ENCRYPT_ROOTFS = "${@bb.utils.contains("IMAGE_FEATURES", "read-only-rootfs", "0", "1", d)}"
TF_ENCRYPT_ROOTFS:ccimx9 = "0"
TF_ENCRYPT_ROOTFS:ccmp1 = "0"
TF_ENCRYPT_ROOTFS:ccmp2 = "0"
TF_FILE_BASED_ENCRYPT = "0"
TF_FILE_BASED_ENCRYPT:ccimx9 = "1"
TF_FILE_BASED_ENCRYPT:ccmp1 = "1"
TF_FILE_BASED_ENCRYPT:ccmp2 = "1"
TF_FIP_ENCRYPT_KEYNAME = "encryption_key_fip.bin"
TF_FIP_ENCRYPT_KEYNAME:ccmp13 = "encryption_key_fip.txt"
TF_HYBRID_PKI = "0"
TF_HYBRID_PKI:ccimx95 = "1"
TF_SIGN_ARTIFACTS = "1"
TF_SIGN_ARTIFACTS:ccmp1 = "0"
TF_SIGN_ARTIFACTS:ccmp2 = "0"
TF_SIGN_FIT_STM = "0"
TF_SIGN_FIT_STM:ccmp1 = "1"
TF_SIGN_FIT_STM:ccmp2 = "1"

# NXP-based sign a FIT-format boot artifact
TRUSTFENCE_SIGN_FIT_NXP = "0"
TRUSTFENCE_SIGN_FIT_NXP:ccimx9 = "${TRUSTFENCE_SIGN_ARTIFACTS}"

IMAGE_FEATURES += "dey-trustfence"

# ---------------------------------
#  Usage of FIT Image signed
# ---------------------------------

# key to sign FIT config nodes
TRUSTFENCE_FIT_CFG_SIGN_KEYNAME ?= "fitcfg"
# key to sign FIT image nodes
TRUSTFENCE_FIT_IMG_SIGN_KEYNAME ?= "fitimg"

# Function to generate a PKI tree (with lock dir protection)
GENPKI_LOCK_DIR = "${TRUSTFENCE_KEYS_PATH}/.genpki.lock"
gen_pki_tree() {
	if mkdir -p ${GENPKI_LOCK_DIR}; then
		if [ "${DEY_SOC_VENDOR}" = "NXP" ]; then
			trustfence-gen-pki.sh ${TRUSTFENCE_KEYS_PATH}
		elif [ "${DEY_SOC_VENDOR}" = "STM" ]; then
			export CONFIG_SIGN_KEYS_PATH="${TRUSTFENCE_KEYS_PATH}"
			if [ "${TRUSTFENCE_ENCRYPT}" = "1" ]; then
				export CONFIG_FIP_ENCRYPT_KEYNAME="${TRUSTFENCE_FIP_ENCRYPT_KEYNAME}"
				export CONFIG_FSBL_ENCRYPT_KEYNAME="${TRUSTFENCE_FSBL_ENCRYPT_KEYNAME}"
				if [ "${DIGI_SOM}" = "ccmp25" ]; then
					export CONFIG_RPROC_ENCRYPT_KEYNAME="${TRUSTFENCE_RPROC_ENCRYPT_KEYNAME}"
				fi
			fi
			trustfence-gen-pki.sh -p ${DIGI_SOM}
		fi
		rm -rf ${GENPKI_LOCK_DIR}
	else
		bbfatal "Could not get lock to generate PKI tree"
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

copy_public_key() {
	if [ "${TRUSTFENCE_SIGN}" = "1" ]; then
		# Make sure a valid PKI exists before attempting to copy the key
		check_gen_pki_tree

		if [ "${TF_HYBRID_PKI}" = "1" ]; then
			set -- "${TRUSTFENCE_KEYS_PATH}"/classic/keys/SRK"${TRUSTFENCE_KEY_INDEX}"_*_key.pub
			[ "$#" -eq 1 ] && [ -f "$1" ] || bbfatal "Missing SRK${TRUSTFENCE_KEY_INDEX} public key"
			PUBLIC_KEY="$1"
		elif [ "${DEY_SOC_VENDOR}" = "NXP" ]; then
			KEY_INDEX="$(expr ${TRUSTFENCE_KEY_INDEX} + 1)"
			PUBLIC_KEY="${TRUSTFENCE_KEYS_PATH}/crts/key${KEY_INDEX}.pub"
			# The new hab/ahab_pki_tree.sh script extracts the public keys after the PKI
			# generation and leaves them in the crts/ folder. However, the PKI tree may
			# already exist, the PKI generation script not called, and then the public
			# keys may not be available. This is a fall-back to generate at least the
			# selected public key.
			if [ ! -f "${PUBLIC_KEY}" ]; then
				if [ "${TRUSTFENCE_SIGN_MODE}" = "HAB" ]; then
					CERT_IMG="$(echo ${TRUSTFENCE_KEYS_PATH}/crts/IMG${KEY_INDEX}*crt.pem)"
				elif [ "${TRUSTFENCE_SIGN_MODE}" = "AHAB" ]; then
					CERT_IMG="$(echo ${TRUSTFENCE_KEYS_PATH}/crts/SRK${KEY_INDEX}*crt.pem)"
				else
					bberror "Unknown TRUSTFENCE_SIGN_MODE value"
					exit 1
				fi
				# Extract the public key from the certificate.
				openssl x509 -pubkey -noout -in "${CERT_IMG}" > "${PUBLIC_KEY}"
			fi
		elif [ "${DEY_SOC_VENDOR}" = "STM" ]; then
			if [ "${DIGI_SOM}" = "ccmp15" ]; then
				PUBLIC_KEY="${TRUSTFENCE_KEYS_PATH}/keys/publicKey.pem"
			else
				PUBLIC_KEY="${TRUSTFENCE_KEYS_PATH}/keys/publicKey0${TRUSTFENCE_KEY_INDEX}.pem"
			fi
		else
			echo "ERROR: Cannot determine the public key"
			exit 1
		fi
		# Copy the public key to the rootfs
		install -d ${IMAGE_ROOTFS}${sysconfdir}/ssl/certs
		cp -f "${PUBLIC_KEY}" "${IMAGE_ROOTFS}${sysconfdir}/ssl/certs/key.pub"
	fi
}
ROOTFS_POSTPROCESS_COMMAND:append = " copy_public_key"

python () {
    import binascii
    import hashlib
    import os

    # Check backwards compatibility
    if d.getVar("TRUSTFENCE_SIGN_KEYS_PATH"):
        d.setVar("TRUSTFENCE_KEYS_PATH", d.getVar("TRUSTFENCE_SIGN_KEYS_PATH"))
        if d.getVar("TRUSTFENCE_DEK_PATH"):
            DEK_PATH = os.path.dirname(d.getVar("TRUSTFENCE_DEK_PATH"))
            if (d.getVar("TRUSTFENCE_KEYS_PATH") != DEK_PATH):
                bb.fatal('[trustfence] TRUSTFENCE_DEK_PATH is deprecated; Set new variable TRUSTFENCE_KEYS_PATH to the directory containing both your sign and encryption keys.')
    if d.getVar("TRUSTFENCE_DEK_PATH"):
        if (d.getVar("TRUSTFENCE_DEK_PATH") != "0"):
            bb.warnonce('[trustfence] TRUSTFENCE_DEK_PATH is deprecated; Set new variable TRUSTFENCE_KEYS_PATH to the directory containing both your sign and encryption keys.')
        else:
            bb.fatal('[trustfence] TRUSTFENCE_DEK_PATH is deprecated; To disable encryption set new variable TRUSTFENCE_ENCRYPT.')

    # Secure console configuration
    if (d.getVar("TRUSTFENCE_CONSOLE_DISABLE") == "1"):
        d.appendVar("UBOOT_TF_CONF", "CONFIG_CONSOLE_DISABLE=y ")
        if d.getVar("TRUSTFENCE_CONSOLE_PASSPHRASE_ENABLE"):
            passphrase_hash = hashlib.sha256(d.getVar("TRUSTFENCE_CONSOLE_PASSPHRASE_ENABLE").encode()).hexdigest()
            if (d.getVar("DEY_SOC_VENDOR") == "NXP"):
                d.appendVar("UBOOT_TF_CONF", 'CONFIG_CONSOLE_ENABLE_PASSPHRASE=y CONFIG_CONSOLE_ENABLE_PASSPHRASE_KEY="%s" ' % passphrase_hash)
            elif (d.getVar("DEY_SOC_VENDOR") == "STM"):
                d.appendVar("UBOOT_TF_CONF", 'CONFIG_AUTOBOOT_KEYED=y CONFIG_AUTOBOOT_ENCRYPTION=y CONFIG_AUTOBOOT_STOP_STR_ENABLE=y CONFIG_AUTOBOOT_STOP_STR_SHA256="%s" ' % passphrase_hash)
        elif d.getVar("TRUSTFENCE_CONSOLE_GPIO_ENABLE"):
            d.appendVar("UBOOT_TF_CONF", 'CONFIG_CONSOLE_ENABLE_GPIO=y CONFIG_CONSOLE_ENABLE_GPIO_NAME="%s" ' % d.getVar("TRUSTFENCE_CONSOLE_GPIO_ENABLE"))
            if (d.getVar("DEY_SOC_VENDOR") == "NXP"):
                if d.getVar("TRUSTFENCE_CONSOLE_GPIO_ENABLE_ACTIVE_LOW") == "1":
                    d.appendVar("UBOOT_TF_CONF", "CONFIG_CONSOLE_ENABLE_GPIO_ACTIVE_LOW=y ")
                else:
                    d.appendVar("UBOOT_TF_CONF", '"# CONFIG_CONSOLE_ENABLE_GPIO_ACTIVE_LOW is not set" ')

    # Secure boot configuration
    if (d.getVar("TRUSTFENCE_SIGN") == "1"):
        # Set STM-specific variables for signing images
        if (d.getVar("DEY_SOC_VENDOR") == "STM"):
            d.setVar("SIGN_ENABLE", "1")
            d.setVar("EXTERNAL_KEY_CONF", "1")
            d.setVar("SIGN_TOOL", "STM32_SigningTool_CLI")
            if (d.getVar("DIGI_SOM") == "ccmp15" ):
                d.setVar("SIGN_KEY", d.getVar("TRUSTFENCE_KEYS_PATH") + "/keys/privateKey.pem");
                d.setVar("TRUSTFENCE_PASSWORD_FILE", d.getVar("TRUSTFENCE_KEYS_PATH") + "/keys/key_pass.txt")
                d.setVar("TRUSTFENCE_COPRO_SIGN_KEY", d.getVar("TRUSTFENCE_KEYS_PATH") + "/rproc-keys/publicKey.pem")
            else:
                d.setVar("SIGN_KEY", d.getVar("TRUSTFENCE_KEYS_PATH") + "/keys/privateKey0%s.pem" % d.getVar("TRUSTFENCE_KEY_INDEX"));
                d.setVar("TRUSTFENCE_PASSWORD_FILE", d.getVar("TRUSTFENCE_KEYS_PATH") + "/keys/key_pass0%s.txt" % d.getVar("TRUSTFENCE_KEY_INDEX"))
                if (d.getVar("SIGN_COPRO_ENABLE") == "1" ):
                    d.setVar("SIGN_COPRO_ECC_PRIVKEY", d.getVar("TRUSTFENCE_KEYS_PATH") + "/rproc-keys/privateKey.pem")
                    d.setVar("SIGN_COPRO_ECC_PRIVKEY_%s" % (d.getVar("STM32MP_SOC_NAME").strip()), d.getVar("SIGN_COPRO_ECC_PRIVKEY"))
                    d.setVar("SIGN_COPRO_ECC_INFOKEY", d.getVar("TRUSTFENCE_KEYS_PATH") + "/rproc-keys/publicKey.der")
                    d.setVar("SIGN_COPRO_ECC_INFOKEY_%s" % (d.getVar("STM32MP_SOC_NAME").strip()), d.getVar("SIGN_COPRO_ECC_INFOKEY"))
                    d.setVar("TRUSTFENCE_COPRO_PASSWORD_FILE", d.getVar("TRUSTFENCE_KEYS_PATH") + "/rproc-keys/key_pass.txt")
                    d.setVar("SIGN_COPRO_ECC_PASS_%s" % (d.getVar("STM32MP_SOC_NAME").strip()), "UNDEFINED");
            d.setVar("SIGN_KEY_%s" % (d.getVar("STM32MP_SOC_NAME").strip()), d.getVar("SIGN_KEY"));
            # Set a dummy value to avoid a build issue in ST sign-stm32mp class
            d.setVar('SIGN_KEY_PASS', "UNDEFINED")
            d.setVar("SIGN_KEY_PUB_%s" % (d.getVar("STM32MP_SOC_NAME").strip()), "UNDEFINED");
            d.setVar("SIGN_M33DDR_KEY_%s" % (d.getVar("STM32MP_SOC_NAME").strip()), "UNDEFINED");
            d.setVar("SIGN_M33FW_KEY_%s" % (d.getVar("STM32MP_SOC_NAME").strip()), "UNDEFINED");
            d.setVar("SIGN_M33DDR_KEY_PASS_%s" % (d.getVar("STM32MP_SOC_NAME").strip()), "UNDEFINED");
            d.setVar("SIGN_M33FW_KEY_PASS_%s" % (d.getVar("STM32MP_SOC_NAME").strip()), "UNDEFINED");

        d.appendVar("UBOOT_TF_CONF", "CONFIG_SIGN_IMAGE=y ")
        if (d.getVar("TRUSTFENCE_SIGN_ARTIFACTS") == "1"):
            d.appendVar("UBOOT_TF_CONF", "CONFIG_AUTH_ARTIFACTS=y ")
            if (d.getVar("TRUSTFENCE_SIGN_FIT_NXP") == "1"):
                d.appendVar("UBOOT_TF_CONF", '"# CONFIG_CMD_BOOTI is not set" ')
                d.appendVar("UBOOT_TF_CONF", '"# CONFIG_LEGACY_IMAGE_FORMAT is not set" ')
                d.appendVar("UBOOT_TF_CONF", "CONFIG_SHA256=y ")
        if (d.getVar("TRUSTFENCE_READ_ONLY_ROOTFS") == "1"):
            d.appendVar("UBOOT_TF_CONF", "CONFIG_AUTHENTICATE_SQUASHFS_ROOTFS=y ")
        if d.getVar("TRUSTFENCE_KEYS_PATH"):
            d.appendVar("UBOOT_TF_CONF", 'CONFIG_SIGN_KEYS_PATH="%s" ' % d.getVar("TRUSTFENCE_KEYS_PATH"))
        if d.getVar("TRUSTFENCE_KEY_INDEX"):
            d.appendVar("UBOOT_TF_CONF", "CONFIG_KEY_INDEX=%s " % d.getVar("TRUSTFENCE_KEY_INDEX"))
        if (d.getVar("DEY_SOC_VENDOR") == "NXP"):
            if (d.getVar("TRUSTFENCE_ENCRYPT") == "1"):
                d.appendVar("UBOOT_TF_CONF", 'CONFIG_DEK_PATH="%s/%s" ' % (d.getVar("TRUSTFENCE_KEYS_PATH"), d.getVar("TRUSTFENCE_DEK_ENCRYPT_KEYNAME")))
            if d.getVar("TRUSTFENCE_SIGN_MODE"):
                d.appendVar("UBOOT_TF_CONF", 'CONFIG_SIGN_MODE="%s" ' % d.getVar("TRUSTFENCE_SIGN_MODE"))
        elif (d.getVar("DEY_SOC_VENDOR") == "STM"):
            if (d.getVar("TRUSTFENCE_ENCRYPT") == "1"):
                d.setVar("ENCRYPT_ENABLE", "1")
                d.setVar("ENCRYPT_FSBL_KEY", '%s/%s' % (d.getVar("TRUSTFENCE_KEYS_PATH"), d.getVar("TRUSTFENCE_FSBL_ENCRYPT_KEYNAME")))
                d.setVar("ENCRYPT_FSBL_KEY_%s" % (d.getVar("STM32MP_SOC_NAME").strip()), d.getVar("ENCRYPT_FSBL_KEY"))
                d.setVar("ENCRYPT_FIP_KEY", '%s/%s' % (d.getVar("TRUSTFENCE_KEYS_PATH"), d.getVar("TRUSTFENCE_FIP_ENCRYPT_KEYNAME")))
                d.setVar("ENCRYPT_FIP_KEY_%s" % (d.getVar("STM32MP_SOC_NAME").strip()), d.getVar("ENCRYPT_FIP_KEY"))
                if (d.getVar("ENCRYPT_COPRO_ENABLE") == "1"):
                    d.setVar("ENCRYPT_COPRO_KEY", '%s/%s' % (d.getVar("TRUSTFENCE_KEYS_PATH"), d.getVar("TRUSTFENCE_RPROC_ENCRYPT_KEYNAME")))
                    d.setVar("ENCRYPT_COPRO_KEY_%s" % (d.getVar("STM32MP_SOC_NAME").strip()), d.getVar("ENCRYPT_COPRO_KEY"))

        if (d.getVar("TRUSTFENCE_SIGN_FIT_STM") == "1"):
            # FIT-related variables
            # Create keys if not defined
            d.setVar("FIT_GENERATE_KEYS", "1")
            # Sign individual images (prevents running unsigned images in FIT)
            d.setVar("FIT_SIGN_INDIVIDUAL", "1")
            # Set variables required by poky to sign FIT image
            d.setVar("UBOOT_SIGN_KEYNAME", d.getVar("TRUSTFENCE_FIT_CFG_SIGN_KEYNAME"))
            d.setVar("UBOOT_SIGN_IMG_KEYNAME", d.getVar("TRUSTFENCE_FIT_IMG_SIGN_KEYNAME"))
            d.setVar("UBOOT_MKIMAGE_DTCOPTS", "-I dts -O dtb -p 2000")
            # Enable FIT signing support
            d.setVar("UBOOT_SIGN_ENABLE", d.getVar("TRUSTFENCE_SIGN"))
            # Set path to FIT signing keys
            d.setVar("UBOOT_SIGN_KEYDIR", "%s/fit" % d.getVar("TRUSTFENCE_KEYS_PATH"))

    else:
        # Disable signing artifacts if TRUSTFENCE_SIGN != 1
        d.setVar("TRUSTFENCE_SIGN_ARTIFACTS", "0")

    if (d.getVar("TRUSTFENCE_ENCRYPT_ENVIRONMENT") == "1"):
        d.appendVar("UBOOT_TF_CONF", "CONFIG_ENV_ENCRYPT=y ")

    # Provide sane default values for SWUPDATE class in case Trustfence is enabled
    if (d.getVar("TRUSTFENCE_SIGN") == "1"):
        # Enable package signing.
        d.setVar("SWUPDATE_SIGNING", "RSA")

        # Retrieve the keys path to use.
        keys_path = d.getVar("TRUSTFENCE_KEYS_PATH")

        # Retrieve the key index to use.
        key_index = 0
        if (d.getVar("TRUSTFENCE_KEY_INDEX")):
            key_index = int(d.getVar("TRUSTFENCE_KEY_INDEX"))
        key_index_1 = key_index + 1

        # Set the private key template, it will be expanded later in 'swu' recipes once keys are generated.
        if (d.getVar("DEY_SOC_VENDOR") == "NXP"):
            if (d.getVar("TRUSTFENCE_SIGN_MODE", "") == "AHAB"):
                if (d.getVar("TF_HYBRID_PKI") == "1"):
                    d.setVar("SWUPDATE_PRIVATE_KEY_TEMPLATE", keys_path + "/classic/keys/SRK" + str(key_index) + "_*_key.pem")
                else:
                    d.setVar("SWUPDATE_PRIVATE_KEY_TEMPLATE", keys_path + "/keys/SRK" + str(key_index_1) + "*key.pem")
                d.setVar("CONFIG_SIGN_MODE", "AHAB")
            else:
                d.setVar("SWUPDATE_PRIVATE_KEY_TEMPLATE", keys_path + "/keys/IMG" + str(key_index_1) + "*key.pem")
                d.setVar("CONFIG_SIGN_MODE", "HAB")
            # Set the key password.
            d.setVar("SWUPDATE_PASSWORD_FILE", keys_path + "/keys/key_pass.txt")
        elif (d.getVar("DEY_SOC_VENDOR") == "STM"):
            d.setVar("SWUPDATE_PRIVATE_KEY_TEMPLATE", d.getVar("SIGN_KEY"))
            # Set the key password.
            if (d.getVar("DIGI_SOM") == "ccmp15"):
                d.setVar("SWUPDATE_PASSWORD_FILE", keys_path + "/keys/key_pass.txt")
            else:
                d.setVar("SWUPDATE_PASSWORD_FILE", keys_path + "/keys/key_pass0" + str(key_index) + ".txt")

    # Enable partition encryption if rootfs encryption is enabled
    if (d.getVar("TRUSTFENCE_ENCRYPT_ROOTFS") == "1"):
        d.setVar("TRUSTFENCE_ENCRYPT_PARTITIONS", "1");

    # Enable the trustfence initramfs if and only if partition encryption is enabled
    # and not using a read-only rootfs
    if (d.getVar("TRUSTFENCE_ENCRYPT_PARTITIONS") == "1" and \
        d.getVar("STORAGE_MEDIA") == "mmc" and \
        d.getVar("TRUSTFENCE_READ_ONLY_ROOTFS") == "0"):
        d.setVar("TRUSTFENCE_INITRAMFS_IMAGE", "dey-image-trustfence-initramfs");
    else:
        d.setVar("TRUSTFENCE_INITRAMFS_IMAGE", "");
}
