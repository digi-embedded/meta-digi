# Copyright (C) 2023-2026, Digi International Inc.

# For the ccimx93 install only tensorflow-lite engine, as it is
# the only one supported in the NPU. This reduces significantly
# the rootfs image size.
ML_PKGS:ccimx93 = "tensorflow-lite"

# CC95 demos use TensorFlow Lite with the integrated Neutron NPU. Do not
# install other inference engines, their tests, or the external Ara-2 SDK.
ML_PKGS:ccimx95 = "tensorflow-lite"
ML_NNSTREAMER_PKGS:ccimx95 = "nnstreamer nnstreamer-tensorflow-lite"
NEUTRON_PKGS:ccimx95 = " \
    neutron \
    tensorflow-lite-neutron-delegate \
    eiq-examples-npu-utils \
"
ARA240_PKGS:ccimx95 = ""

# Install NXP's NNStreamer examples and pre-converted Neutron models.
RDEPENDS:${PN}:append:ccimx95 = " nxp-nnstreamer-examples"
