# Copyright (C) 2026, Digi International Inc.

SUMMARY = "Qualcomm's wireless driver for qca65xx"
DESCRIPTION = "qcacld-3.0 module"
LICENSE = "ISC"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/ISC;md5=f3b90e78ea0cffb20bf5cca7947a896d"

# Reference Qualcomm tag/version
PV = "v5.2.1.123Z"

QCACLD_SRCBRANCH = "wlan-cld3.driver.lnx.2.0.r181-rel"
QCA_WIFI_HOST_CMN_SRCBRANCH = "wlan-cmn.driver.lnx.2.0.r179-rel"
FW_API_SRCBRANCH = "wlan-api.lnx.1.0.r290-rel"
MDM_INIT_SRCBRANCH = "wlan-tools.lnx.1.0.r101-rel"

SRCREV_FORMAT = "qcacld_qca-wifi-host_fw-api_mdm-init"

# Tag: CHSS.LNX_FSL.5.2.2.r2-00300-QCAAUTOHOSTHZ (in all the repos)
SRCREV_qcacld = "ffa373a042039246910157d67618cdf8a69f6e90"
SRCREV_qca-wifi-host = "abebb3510f0e1ad89b7d641327e22a875fab18c2"
SRCREV_fw-api = "467495f8c481f0c04d65188e8a80f5d5a192d3d9"
SRCREV_mdm-init = "ed7aa53769c6039c0f8314a9686c1f42dbb1a14a"

SRC_URI = " \
    git://git.codelinaro.org/clo/la/platform/vendor/qcom-opensource/wlan/qcacld-3.0.git;protocol=https;branch=${QCACLD_SRCBRANCH};name=qcacld \
    git://git.codelinaro.org/clo/la/platform/vendor/qcom-opensource/wlan/qca-wifi-host-cmn.git;protocol=https;branch=${QCA_WIFI_HOST_CMN_SRCBRANCH};destsuffix=qca-wifi-host-cmn;name=qca-wifi-host \
    git://git.codelinaro.org/clo/la/platform/vendor/qcom-opensource/wlan/fw-api.git;protocol=https;branch=${FW_API_SRCBRANCH};destsuffix=fw-api;name=fw-api \
    git://git.codelinaro.org/clo/le/qcom-opensource/mdm-init.git;protocol=https;branch=${MDM_INIT_SRCBRANCH};destsuffix=mdm-init;name=mdm-init \
    file://0001-qcacld-3.0-replace-sched_setscheduler-with-sched_set.patch \
    file://0002-qcacld-3.0-cfg-try-to-get-MACs-from-device-tree-entr.patch \
    file://0003-qcacld-3.0-ol_fw-add-regdmn-module-parameter.patch \
    file://0004-qcacld-3.0-wlan_hdd_main-enable-11d-when-regdmn-Worl.patch \
    file://0005-qcacld-3.0-support-linux-6.18.patch \
    file://0007-qcacld-3.0-cfg-use-request_firmware_direct-for-WLAN-.patch \
    file://0008-qcacld-3.0-add-module-parameter-to-enable-the-p2p-in.patch \
    file://0010-qcacld-3.0-guard-roaming_info-in-reassociation-compl.patch \
    file://0011-qcacld-3.0-accept-user-regulatory-country-hints.patch \
    file://0012-qcacld-3.0-enable-RSSI-scans-without-roam-offload.patch \
    file://0001-qca-wifi-host-cmn-fix-build-issue-enabling-debug-for.patch;patchdir=${UNPACKDIR}/qca-wifi-host-cmn; \
    file://0002-qca-wifi-host-cmn-replace-sched_setscheduler-with-sc.patch;patchdir=${UNPACKDIR}/qca-wifi-host-cmn; \
    file://0003-qca-wifi-host-cmn-support-linux-6.18.patch;patchdir=${UNPACKDIR}/qca-wifi-host-cmn; \
    file://0004-qca-wifi-host-cmn-fix-frag-cache-linux-6.13.patch;patchdir=${UNPACKDIR}/qca-wifi-host-cmn; \
    file://0005-qca-wifi-host-cmn-update-sysctl-handlers.patch;patchdir=${UNPACKDIR}/qca-wifi-host-cmn; \
    file://0006-qca-wifi-host-cmn-fix-pktlog-init-linux-6.12.patch;patchdir=${UNPACKDIR}/qca-wifi-host-cmn; \
"

inherit module

DEPENDS = " \
    virtual/kernel \
    coreutils-native \
"

# Selects whether the interface is SDIO or PCI
QUALCOMM_WIFI_INTERFACE ?= "sdio"
QUALCOMM_WIFI_INTERFACE:ccimx8x = "pci"

WLAN_CONFIG_INI = "${@oe.utils.conditional('QUALCOMM_WIFI_INTERFACE', 'sdio' , \
                                           'QCA6574AU.LE.2.2.1_Rome_SDIO_qcacld-3.0.ini', \
                                           'QCA6574AU.LE.2.2.1_Rome_PCIe_qcacld-3.0.ini', d)}"

SRC_URI:append = " \
    file://81-qcom-wifi.rules \
"

FILES_SDIO = " \
    file://modprobe-qualcomm.conf \
    file://qualcomm.sh \
    file://0006-qcacld-3.0-wma_data-disable-SDIO-warning-to-avoid-lo.patch \
    file://0009-qcacld-3.0-set-tx-comp-req-false-in-STA-mode.patch \
"

SRC_URI:append = "${@oe.utils.conditional('QUALCOMM_WIFI_INTERFACE', 'sdio' , '${FILES_SDIO}', '', d)}"

WLAN_MODULE_NAME ?= "wlan"

EXTRA_OEMAKE += "CONFIG_WLAN_FEATURE_11W=y \
                 CONFIG_LINUX_QCMBR=y \
                 CONFIG_QCA_CLD_WLAN_PROFILE=qca6174 \
                 CONFIG_WLAN_DISABLE_EXPORT_SYMBOL=y \
                 MODNAME=${WLAN_MODULE_NAME} \
"

# Flags for SDIO interface with wifi
FLAGS_SDIO = "CONFIG_CLD_HL_SDIO_CORE=y"
EXTRA_OEMAKE += "${@oe.utils.conditional('QUALCOMM_WIFI_INTERFACE', 'sdio' , '${FLAGS_SDIO}', '', d)}"

# Flags for PCI interface with wifi
FLAGS_PCI = "CONFIG_ROME_IF=pci"
EXTRA_OEMAKE += "${@oe.utils.conditional('QUALCOMM_WIFI_INTERFACE', 'pci' , '${FLAGS_PCI}', '', d)}"

# Flag to compile the debug version (y - enabled, n - disabled)
EXTRA_OEMAKE += "CONFIG_WLAN_DEBUG_VERSION=n"

# Flag to define the maximum virtual interfaces
EXTRA_OEMAKE += "CONFIG_WLAN_MAX_VDEVS=4"

# Fix buildpaths issue
DEBUG_PREFIX_MAP:append = " \
    -ffile-prefix-map=${UNPACKDIR}/qca-wifi-host-cmn=${TARGET_DBGSRC_DIR}/cmn \
"

do_compile:prepend() {
	export BUILD_VER=${PV}
}

MMC_NODE ?= "30b40000.mmc"
MMC_NODE:ccimx6ul = "2190000.mmc"

do_install:append() {
	if [ "${QUALCOMM_WIFI_INTERFACE}" = "sdio" ]; then
		install -d ${D}${sysconfdir}/modprobe.d
		install -m 0644 ${UNPACKDIR}/modprobe-qualcomm.conf ${D}${sysconfdir}/modprobe.d/qualcomm.conf
		install -d ${D}${sysconfdir}/udev/scripts
		install -m 0755 ${UNPACKDIR}/qualcomm.sh ${D}${sysconfdir}/udev/scripts/
		sed -i -e "s/##NODE##/${MMC_NODE}/g" ${D}${sysconfdir}/udev/scripts/qualcomm.sh
	fi

	install -d ${D}${base_libdir}/firmware/wlan/
	install -m 0644 ${UNPACKDIR}/mdm-init/wlan_standalone/${WLAN_CONFIG_INI} ${D}${base_libdir}/firmware/wlan/qcom_cfg.ini
	# Set regulatory STRICT mode
	sed -i -e "s/gRegulatoryChangeCountry=1/gRegulatoryChangeCountry=0/g" ${D}${base_libdir}/firmware/wlan/qcom_cfg.ini
	# Disable SIFS Burst support
	sed -i -e "s/gEnableSifsBurst=1/gEnableSifsBurst=0/g" ${D}${base_libdir}/firmware/wlan/qcom_cfg.ini
	# Enable channel bonding on 2.4GHz band
	sed -i -e "/^#Channel Bonding/a gChannelBondingMode24GHz=1" ${D}${base_libdir}/firmware/wlan/qcom_cfg.ini
	# Disable 802.11d support
	sed -i -e "s/g11dSupportEnabled=1/g11dSupportEnabled=0/g" ${D}${base_libdir}/firmware/wlan/qcom_cfg.ini

	install -d ${D}${sysconfdir}/udev/rules.d
	install -m 0644 ${UNPACKDIR}/81-qcom-wifi.rules ${D}${sysconfdir}/udev/rules.d/

	# Overwrite "qcom_cfg.ini" if QUALCOMM_FW_CCX_TAGS is enabled
	if [ -f "${UNPACKDIR}/WCNSS_qcom_cfg-ccx.ini" ]; then
		cp --remove-destination ${UNPACKDIR}/WCNSS_qcom_cfg-ccx.ini ${D}${base_libdir}/firmware/wlan/qcom_cfg.ini
	fi

	# Enable INDOOR support
	sed -i -e '/^gindoor_channel_support=/d' \
		-e '/^END$/i gindoor_channel_support=1' \
		${D}${base_libdir}/firmware/wlan/qcom_cfg.ini

	# QCA3 expects a negative RSSI; preserve the supplied magnitude.
	sed -i -e 's/^gNeighborLookupThreshold=\([0-9][0-9]*\)$/gNeighborLookupThreshold=-\1/' \
		${D}${base_libdir}/firmware/wlan/qcom_cfg.ini
}

do_install:append:ccimx6ul() {
	# Set MCS value to MCS0-7
	sed -i -e "s/gVhtTxMCS=2/gVhtTxMCS=0/g" ${D}${base_libdir}/firmware/wlan/qcom_cfg.ini
}

FILES:${PN} += " \
    ${@oe.utils.conditional('QUALCOMM_WIFI_INTERFACE', 'sdio' , '${sysconfdir}/modprobe.d/qualcomm.conf', '', d)} \
    ${sysconfdir}/udev/ \
    ${base_libdir}/firmware/wlan/qcom_cfg.ini \
"

COMPATIBLE_MACHINE = "(ccimx6$|ccimx6ul|ccimx8m|ccimx8x)"
