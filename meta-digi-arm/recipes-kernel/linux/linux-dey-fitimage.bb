require recipes-kernel/linux/linux-yocto-fitimage.bb

SUMMARY = "DEY Linux kernel FIT image"

require ${@oe.utils.conditional('TRUSTFENCE_SIGN', '1', 'recipes-kernel/linux/linux-trustfence.inc', '', d)}

FILESEXTRAPATHS:prepend := "${THISDIR}/../../recipes-bsp/u-boot/u-boot-dey:"

# Include the plain-text U-Boot script as a FIT script node.
SRC_URI += "file://boot.txt"
FIT_UBOOT_ENV = "boot.txt"

do_deploy:append() {
    ln -snf fitImage "${DEPLOYDIR}/${KERNEL_DEPLOYSUBDIR}/fitImage-${MACHINE}.bin"
}
