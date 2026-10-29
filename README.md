# Digi Embedded Yocto (DEY) 6.0
## Release 6.0-r1

This document provides information about Digi Embedded Yocto,
Digi International's professional embedded Yocto development environment.

Digi Embedded Yocto 6.0 is based on the Yocto Project(TM) 6.0 (Wrynose) release.

For a full list of supported features and interfaces please refer to the
online documentation.

# Tested OS versions

The current release has been verified and tested with the following
OS versions:

* Ubuntu 22.04
* Ubuntu 24.04

# Supported Platforms

Software for the following hardware platforms is in production support:

## ConnectCore 95
* ConnectCore 95 SMT System-on-Module (SOM)
  * [CC-WMX-B30F-B1](https://www.digi.com/products/models/cc-wmx-b30f-b1)
  * [CC-MX-B30F-B1](https://www.digi.com/products/models/cc-mx-b30f-b1)
  * [CC-WMX-B38E-B1](https://www.digi.com/products/models/cc-wmx-b38e-b1)
  * [CC-MX-B38E-B1](https://www.digi.com/products/models/cc-mx-b38e-b1)
  * [CC-WMX-B88D-B1](https://www.digi.com/products/models/cc-wmx-b88d-b1)
  * [CC-MX-B88D-B1](https://www.digi.com/products/models/cc-mx-b88d-b1)
* ConnectCore 95 SMARC System-on-Module (SOM)
  * [CC-MX-B88D-BS](https://www.digi.com/products/models/cc-mx-b88d-bs)
  * [CC-WMX-B30F-BS](https://www.digi.com/products/models/cc-wmx-b30f-bs)
  * [CC-WMX-B38E-BS](https://www.digi.com/products/models/cc-wmx-b38e-bs)
* ConnectCore 95 Development Kit (DVK)
  * [CC-WMX95-KIT](https://www.digi.com/products/models/cc-wmx95-kit) ([Get Started](https://www.digi.com/resources/documentation/digidocs/embedded/dey/5.0/cc95/yocto-gs_index))
  * [CC-WMX95-2G-KIT](https://www.digi.com/products/models/cc-wmx95-2g-kit)

## ConnectCore 93
* ConnectCore 93 System-on-Module (SOM)
  * [CC-WMX-YC7D-KN](https://www.digi.com/products/models/cc-wmx-yc7d-kn)
  * [CC-MX-YC7D-ZN](https://www.digi.com/products/models/cc-mx-yc7d-zn)
  * [CC-WMX-ZC6D-L1](https://www.digi.com/products/models/cc-wmx-zc6d-l1)
  * [CC-MX-ZC6D-Z1](https://www.digi.com/products/models/cc-mx-zc6d-z1)
* ConnectCore 93 Development Kit (DVK)
  * [CC-WMX93-KIT](https://www.digi.com/products/models/cc-wmx93-kit) ([Get Started](https://www.digi.com/resources/documentation/digidocs/embedded/dey/5.0/cc93/yocto-gs_index))

## ConnectCore 91
* ConnectCore 91 System-on-Module (SOM)
  * [CC-WMX-F26D-L1](https://www.digi.com/products/models/cc-wmx-f26d-l1)
  * [CC-MX-F26D-Z1](https://www.digi.com/products/models/cc-mx-f26d-z1)

## ConnectCore 6UL
* ConnectCore 6UL System-on-Module (SOM)
  * [CC-WMX-JN7A-NE](https://www.digi.com/products/models/cc-wmx-jn7a-ne)
  * [CC-WMX-JN69-NN](https://www.digi.com/products/models/cc-wmx-jn69-nn)
  * [CC-WMX-JN59-NN](https://www.digi.com/products/models/cc-wmx-jn59-nn)
  * [CC-WMX-JN58-NE](https://www.digi.com/products/models/cc-wmx-jn58-ne)
  * [CC-MX-JN7A-Z1](https://www.digi.com/products/models/cc-mx-jn7a-z1)
  * [CC-MX-JN69-ZN](https://www.digi.com/products/models/cc-mx-jn69-zn)
  * [CC-MX-JN58-Z1](https://www.digi.com/products/models/cc-mx-jn58-z1)

* ConnectCore 6UL SBC Pro
  * [CC-WMX6UL-KIT](https://www.digi.com/products/models/cc-wmx6ul-kit) ([Get Started](https://www.digi.com/resources/documentation/digidocs/embedded/dey/5.0/cc6ul/yocto-gs_index))
  * [CC-SBP-WMX-JN58](https://www.digi.com/products/models/cc-sbp-wmx-jn58)
  * [CC-SBP-WMX-JN7A](https://www.digi.com/products/models/cc-sbp-wmx-jn7a)

# Installation

Digi Embedded Yocto is composed of a set of different Yocto layers that work in
parallel. The layers are specified on a [manifest](https://github.com/digi-embedded/dey-manifest/blob/wrynose/default.xml) file.

To install, please follow the instructions at the dey-manifest [README](https://github.com/digi-embedded/dey-manifest)

# Documentation

Documentation is available online at https://www.digi.com/resources/documentation/digidocs/embedded/

# Downloads

* Demo images: https://ftp1.digi.com/support/digiembeddedyocto/6.0/r1/images/
* Software Development Kit (SDK): https://ftp1.digi.com/support/digiembeddedyocto/6.0/r1/sdk/

# Release Changelog

## 6.0-r1

* Release based on [Yocto 6.0 (Wrynose)](https://www.yoctoproject.org/software-overview/downloads) including:
  * New toolchain based on GLIBC-2.43
  * Updated bluez5 to v5.86
  * Updated busybox to v1.37.0
  * Updated NetworkManager to v1.56.0
  * Updated gstreamer1.0 to v1.28
  * Updated OpenSSL to v3.5.9
  * Package upgrades and security fixes
* NXP-based platforms
  * Added support to ConnectCore 95
  * Added support to ConnectCore 93
  * Added support to ConnectCore 91
  * Added support to ConnectCore 6UL
  * Updated BSP
    * Updated U-Boot v2026.04 (based on tag 'lf-6.18.20-2.0.0' by NXP)
    * Updated Linux kernel v6.18.20 (based on tag 'lf-6.18.20-2.0.0' by NXP)
    * Updated Wireless driver to qcacld-3.0 (based on tag 'CHSS.LNX_FSL.5.2.2.r2-00300' by Qualcomm)
  * Added TrustFence support for ConnectCore 95
  * Added SMARC-bypass mode for ConnectCore 95
  * Added machine-learning demos for ConnectCore 95
  * Migrate from x11 to xwayland on ConnectCore 6UL
* Added support for Wazuh security agent
* Updated LVGL to v9.5
* Updated Container Manager to v1.1.0 including Digi Remote Manager integration

# Known Issues and Limitations

This is a list of known issues and limitations at the time of release. An
updated list can be found on the online documentation.

* Firmware update
  * The software update package must be located in the root level of the
    update media (subfolders are not yet supported).
* Cloud Connector
  * Remote file system management fails with long file names and paths
    (over 255 characters).
* Wireless
  * Performance of the wireless interface is reduced when using concurrent mode,
    as the wireless interface is shared between several different
    functionalities.
  * When using wireless concurrent mode, Digi recommends you keep the different
    modes on the same frequency channels. For example, when configuring access
    point mode on channel 36 in the 5GHz band, connect to the same channel both
    in station mode and Wi-Fi direct so that the radio performance is optimized.
  * When working as an access point, DFS-capable channels in the 5GHz band are
    not supported.
  * For P2P connections Digi recommends "Negotiated GO" modes. The QCA6564
    devices fail to join autonomous groups.
* Mouse input does not work in Flutter-based applications. When launching
  Flutter applications, the system fails to register mouse input. This
  prevents interaction with graphical elements and UI components, impacting
  use cases that rely on pointer input.
  Using a panel with a touchscreen prevents the issue from appearing.
  This issue has been reported to the community, and we are waiting for a fix.
* Mouse clicks stop working in WebKit after running the Aquarium demo or
  video settings icon. After executing the Aquarium WebGL demo in WebKit,
  mouse click events are no longer recognized in subsequent browsing sessions.
  An application restart is required to recover proper mouse functionality.
  This issue has been reported to the community, and we are working together
  on a fix.

## ConnectCore 95

* ConnectCore 95 Development Kit (DVK)
  * RS485 is disabled on DVKv2 because DE/RE# line is an MCA_IO that cannot be
    toggled in interrupt context.

## ConnectCore 93

* ConnectCore 93 System-on-Module (SOM)
  * CPU revision A0 is not supported.

## ConnectCore 6UL

* ConnectCore 6UL System-on-Module (SOM)
  * The UART connected to the Bluetooth chip on early versions of the ConnectCore
    6UL system-on-module (hardware version < 4) cannot properly execute flow
    control. To work around this issue, UART1 of these SOM versions has been
    configured to operate at 115200 bps and without hardware flow control,
    reducing the maximum throughput of this interface.
  * The QCA6564 wireless chip does not support Wake On Wireless LAN.


# Support Contact Information

For support questions please contact Digi Technical Support:

* [Enterprise Support](https://mydigi.secure.force.com/customers/)
* [Product Technical Support](https://www.digi.com/support#support-tools)
* [Support forum](https://www.digi.com/support/forum/)

When you contact Digi Technical Support, include important system details and
device information to help Digi resolve the issue more quickly.

1. In the device, run the command 'sysinfo'. This generates the following file:
   /tmp/&lt;current timestamp>.txt.gz.
2. Attach the &lt;current timestamp>.txt.gz file to your support ticket.
