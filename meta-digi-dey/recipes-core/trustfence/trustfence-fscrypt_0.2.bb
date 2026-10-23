# Copyright (C) 2024-2026 Digi International Inc.

SUMMARY = "Trustfence fscrypt command line tool"
SECTION = "console/tools"
LICENSE = "CLOSED"

TF_FSCRYPT_ARCH = "${TARGET_ARCH}"
TF_FSCRYPT_ARCH:aarch64 = "arm64"

SRC_URI = "${DIGI_PKG_SRC}/${BP}-${TF_FSCRYPT_ARCH}.tar.gz;name=${TARGET_ARCH}"
SRC_URI[aarch64.md5sum] = "8a125d98762cd3d51097699a7718f280"
SRC_URI[aarch64.sha256sum] = "6c7846389f1b30d12b9a8f08bf09db3ed44532c61625d67d1b2334496228099d"
SRC_URI[arm.md5sum] = "0831130450d6f0beeebbb68af9b6af29"
SRC_URI[arm.sha256sum] = "7dee4bbcff21d817bbbc152e904e8091362378446b08ad2d485f373b0da8b83b"

# Trustfence fscrypt based on libteec v1.0.0
SRC_URI:stm32mpcommon = "${DIGI_PKG_SRC}/${BP}-${TF_FSCRYPT_ARCH}-libteec-v1.0.0.tar.gz;name=${TARGET_ARCH}-libteecv1"
SRC_URI[aarch64-libteecv1.md5sum] = "67c2d87312ccae750de8165e82691c63"
SRC_URI[aarch64-libteecv1.sha256sum] = "43c2e900ca8d0aaac15963ffb5a7c57e3dd07613b2fe236955012039027b03f4"
SRC_URI[arm-libteecv1.md5sum] = "6b153a51a4c3b77d8172ce37c6542c59"
SRC_URI[arm-libteecv1.sha256sum] = "bc65a13d234da8d4a9c0cfd6d0a8672e8fe1c1c884180f47121d41bd7dcefafe"

SRC_URI:append = " \
    file://secure-storage-init.service \
    file://secure-storage-init.sh \
    file://secure-storage \
"

# Info to re-sign TA with the key of the current Optee-os revision
DEPENDS += "optee-os python3-native"

TF_FSCRYPT_TA_UUID = "9321d90d-0953-4670-a299-d2722702dc02"

OPTEE_TA_SIGNING_DIR = "${RECIPE_SYSROOT}/sysroot-only/optee-ta-signing"
OPTEE_TA_SIGN_SCRIPT = "${OPTEE_TA_SIGNING_DIR}/sign_encrypt.py"
OPTEE_TA_SIGN_KEY ?= "${OPTEE_TA_SIGNING_DIR}/${@os.path.basename(d.getVar('OPTEE_KEY_FILE'))}"

# Install secure storage service and script
do_install:append() {
    # systemd unit
    install -d ${D}${systemd_unitdir}/system
    install -m 0644 ${UNPACKDIR}/secure-storage-init.service \
        ${D}${systemd_unitdir}/system/secure-storage-init.service

    # script
    install -d ${D}${sbindir}
    install -m 0755 ${UNPACKDIR}/secure-storage-init.sh \
        ${D}${sbindir}/secure-storage-init.sh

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
