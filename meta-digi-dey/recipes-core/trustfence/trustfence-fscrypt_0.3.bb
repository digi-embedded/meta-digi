# Copyright (C) 2024-2026 Digi International Inc.

SUMMARY = "Trustfence fscrypt command line tool"
SECTION = "console/tools"
LICENSE = "CLOSED"

TF_FSCRYPT_ARCH = "${TARGET_ARCH}"
TF_FSCRYPT_ARCH:aarch64 = "arm64"

SRC_URI = "${DIGI_PKG_SRC}/${BP}-${TF_FSCRYPT_ARCH}.tar.gz;name=${TARGET_ARCH}"
SRC_URI[aarch64.md5sum] = "7c15139004239ea44f9cf5a34407873c"
SRC_URI[aarch64.sha256sum] = "2d2220e173cf34352d0f92c447b945fd9662f01700bb402b7c0556cc778b2b8c"
SRC_URI[arm.md5sum] = "0831130450d6f0beeebbb68af9b6af29"
SRC_URI[arm.sha256sum] = "7dee4bbcff21d817bbbc152e904e8091362378446b08ad2d485f373b0da8b83b"

# Trustfence fscrypt based on libteec v1.0.0
SRC_URI:stm32mpcommon = "${DIGI_PKG_SRC}/${BP}-${TF_FSCRYPT_ARCH}-libteec-v1.0.0.tar.gz;name=${TARGET_ARCH}-libteecv1"
SRC_URI[aarch64-libteecv1.md5sum] = "9ee9d38a8f21193369e21f9f4570f3b9"
SRC_URI[aarch64-libteecv1.sha256sum] = "33620f9919d1fb9cce97c9bd7a74d3c8ea655198f5500174ac9ce229f6cc2240"
SRC_URI[arm-libteecv1.md5sum] = "4a52b866a00af8083f021c569ccee5f8"
SRC_URI[arm-libteecv1.sha256sum] = "1e2406e370fbf2063de8812b90681803760f58403884da41a082b2b47f6ac0d7"

SRC_URI:append = " \
    file://secure-storage-init.service \
    file://secure-storage-init.sh \
    file://secure-storage \
"

# Info to re-sign TA with the key of the current Optee-os revision
DEPENDS += "optee-os python3-native"

TF_FSCRYPT_TA_UUID = "9321d90d-0953-4670-a299-d2722702dc02"

OPTEE_KEY_FILE ??= "default.pem"
OPTEE_TA_SIGNING_DIR = "${RECIPE_SYSROOT}/sysroot-only/optee-ta-signing"
OPTEE_TA_SIGN_SCRIPT = "${OPTEE_TA_SIGNING_DIR}/sign_encrypt.py"
OPTEE_TA_SIGN_KEY ?= "${OPTEE_TA_SIGNING_DIR}/${@os.path.basename(d.getVar('OPTEE_KEY_FILE'))}"

# Install secure storage service and script
do_install:append() {
    # systemd unit
    install -d ${D}${systemd_unitdir}/system
    install -m 0644 ${UNPACKDIR}/secure-storage-init.service \
        ${D}${systemd_unitdir}/system/secure-storage-init.service

    # For NXP platforms add condition to only run the service on closed devices
    if [ "${DEY_SOC_VENDOR}" = "NXP" ]; then
        sed -i '/^\[Unit\]$/a ConditionPathExists=/proc/device-tree/digi,tf-closed' \
            "${D}${systemd_unitdir}/system/secure-storage-init.service"
    fi

    # script
    install -d ${D}${sbindir}
    install -m 0755 ${UNPACKDIR}/secure-storage-init.sh \
        ${D}${sbindir}/secure-storage-inith

    # environment
    install -d ${D}${sysconfdir}/default/
    install -m 0644 ${UNPACKDIR}/secure-storage \
        ${D}${sysconfdir}/default/secure-storage
    sed -i -e 's,@TRUSTFENCE_SECURE_STORAGE_DIR@,${TRUSTFENCE_FILE_BASED_ENCRYPT_DIR},g' ${D}${sysconfdir}/default/secure-storage
}

# Sign TA with Optee-OS key
do_sign_ta() {
    TA_ELF="${S}/usr/lib/optee_armtz/${TF_FSCRYPT_TA_UUID}.stripped.elf"
    TA_OUT="${S}/usr/lib/optee_armtz/${TF_FSCRYPT_TA_UUID}.ta"

    test -f "${TA_ELF}" || \
        bbfatal "Missing ${TA_ELF}"

    test -f "${OPTEE_TA_SIGN_SCRIPT}" || \
        bbfatal "Missing ${OPTEE_TA_SIGN_SCRIPT}"

    test -f "${OPTEE_TA_SIGN_KEY}" || \
        bbfatal "Missing ${OPTEE_TA_SIGN_KEY}"

    bbnote "Signing ${TA_ELF} using OP-TEE key ${OPTEE_TA_SIGN_KEY}"
    ${PYTHON} ${OPTEE_TA_SIGN_SCRIPT} sign-enc \
        --key "${OPTEE_TA_SIGN_KEY}" \
        --uuid "${TF_FSCRYPT_TA_UUID}" \
        --in "${TA_ELF}" \
        --out "${TA_OUT}"

    bbnote "Verifying newly signed TA"
    ${PYTHON} ${OPTEE_TA_SIGN_SCRIPT} verify \
        --key "${OPTEE_TA_SIGN_KEY}" \
        --uuid "${TF_FSCRYPT_TA_UUID}" \
        --in "${TA_OUT}"
}

addtask sign_ta after do_prepare_recipe_sysroot do_unpack before do_install

SYSTEMD_SERVICE:${PN} = "secure-storage-init.service"
SYSTEMD_AUTO_ENABLE:${PN} = "${@oe.utils.vartrue('TRUSTFENCE_FILE_BASED_ENCRYPT', 'enable', 'disable', d)}"

# Needed to resolve dependencies to libteec
RDEPENDS:${PN} += "optee-client"

inherit bin_package systemd

INSANE_SKIP:${PN} = "already-stripped"
PACKAGE_ARCH = "${MACHINE_ARCH}"
