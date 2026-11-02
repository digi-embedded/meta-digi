# Copyright (C) 2017-2026, Digi International Inc.

SUMMARY = "TrustFence signing and encryption scripts"
LICENSE = "GPL-2.0-only"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/GPL-2.0-only;md5=801f80980d171dd6425610833a22dbe6"

# Select internal or Github U-Boot repo
UBOOT_URI_STASH = "${DIGI_MTK_GIT}/uboot/u-boot-denx.git;protocol=ssh"
UBOOT_URI_GITHUB = "${DIGI_GITHUB_GIT}/u-boot.git;protocol=https"
UBOOT_GIT_URI ?= "${@oe.utils.conditional('DIGI_INTERNAL_GIT', '1' , '${UBOOT_URI_STASH}', '${UBOOT_URI_GITHUB}', d)}"

SRC_URI = "\
    ${@oe.utils.conditional('DEY_SOC_VENDOR', 'NXP', '${UBOOT_GIT_URI};nobranch=1', '', d)} \
    file://trustfence-sign-artifact-nxp.sh \
    file://trustfence-sign-artifact-spsdk.sh \
    file://trustfence-sign-artifact-stm.sh \
    file://ahab_fit_sign_template.yaml \
    file://trustfence-gen-pki-spsdk.sh \
    file://trustfence-gen-pki-stm.sh \
    file://encrypt_ahab \
    file://encrypt_hab \
    file://sign_ahab \
    file://sign_hab \
"
SRCBRANCH = "v2026.04/maint"
SRCREV = "4774058efcae9b4c6a145660359953a23e2161d6"

S = "${UNPACKDIR}"

# Native and nativesdk recipes clear MACHINEOVERRIDES; add the Digi family
# and SOM back to use the correct sign script
OVERRIDES:append = ":${DIGI_FAMILY}:${DIGI_SOM}"

TF_GEN_PKI_SCRIPT = ""
TF_GEN_PKI_SCRIPT:ccimx95 = "trustfence-gen-pki-spsdk.sh"
TF_GEN_PKI_SCRIPT:ccmp1 = "trustfence-gen-pki-stm.sh"
TF_GEN_PKI_SCRIPT:ccmp2 = "trustfence-gen-pki-stm.sh"
TF_SIGN_ARTIFACT_SCRIPT = "trustfence-sign-artifact-nxp.sh"
TF_SIGN_ARTIFACT_SCRIPT:ccimx95 = "trustfence-sign-artifact-spsdk.sh"
TF_SIGN_ARTIFACT_SCRIPT:ccmp1 = "trustfence-sign-artifact-stm.sh"
TF_SIGN_ARTIFACT_SCRIPT:ccmp2 = "trustfence-sign-artifact-stm.sh"
TF_UBOOT_SIGN_SCRIPT = "sign.sh"
TF_UBOOT_SIGN_SCRIPT:ccimx8m = "sign_spl_fit.sh"
TF_UBOOT_SIGN_SCRIPT:ccimx8x = "sign_spl_ahab.sh"
TF_UBOOT_SIGN_SCRIPT:ccimx9 = "sign_spl_ahab.sh"
TF_UBOOT_SIGN_SCRIPT:ccimx95 = "sign_spsdk_ahab.sh"

do_configure[noexec] = "1"
do_compile[noexec] = "1"

do_install() {
    install -d ${D}${bindir}
    if [ "${DEY_SOC_VENDOR}" = "NXP" ]; then
        # Install templates
        install -d ${D}${bindir}/csf_templates ${D}${bindir}/spsdk
        install -m 0644 encrypt_ahab ${D}${bindir}/csf_templates/
        install -m 0644 encrypt_hab ${D}${bindir}/csf_templates/
        install -m 0644 sign_ahab ${D}${bindir}/csf_templates/
        install -m 0644 sign_hab ${D}${bindir}/csf_templates/
        install -m 0644 ahab_fit_sign_template.yaml ${D}${bindir}/spsdk/
        install -m 0644 ${BP}/scripts/spsdk/* ${D}${bindir}/spsdk/
        install -m 0644 ${BP}/scripts/csf_templates/* ${D}${bindir}/csf_templates/
        # Install U-Boot signing script
        install -m 0755 ${BP}/scripts/${TF_UBOOT_SIGN_SCRIPT} ${D}${bindir}/trustfence-sign-uboot.sh
    fi
    install -m 0755 ${TF_SIGN_ARTIFACT_SCRIPT} ${D}${bindir}/trustfence-sign-artifact.sh
    if [ -n "${TF_GEN_PKI_SCRIPT}" ]; then
        install -m 0755 ${TF_GEN_PKI_SCRIPT} ${D}${bindir}/trustfence-gen-pki.sh
    fi
}
