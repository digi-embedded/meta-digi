# Copyright (C) 2026, Digi International Inc.

SUMMARY = "NXP NNStreamer machine-learning examples"
DESCRIPTION = "NXP's classification, object-detection, face-detection, and face-recognition NNStreamer pipelines for ConnectCore 95"
SECTION = "Machine Learning"
LICENSE = "BSD-3-Clause & GPL-2.0-only"
LIC_FILES_CHKSUM = " \
    file://LICENSE;md5=f8898960dba66bcffe95f21fb60cfcdb \
    file://${COMMON_LICENSE_DIR}/GPL-2.0-only;md5=801f80980d171dd6425610833a22dbe6 \
"

NXP_NNSTREAMER_EXAMPLES_SRC ?= "git://github.com/nxp-imx/nxp-nnstreamer-examples.git;protocol=https"
NXP_DEMO_ASSETS_URL = "https://github.com/nxp-imx-support/nxp-demo-experience-assets/raw/lf-6.18.20_2.0.0/models"
NXP_VISION_MODEL_ZOO_URL = "https://github.com/NXP/eiq-model-zoo/releases/download/v1.0"

SRCBRANCH = "main"
SRCREV = "248ec543e64118bede5edc2b79afd2b877929d91"

# NXP does not currently publish a FaceNet512 model converted for the i.MX95
# Neutron NPU. Temporarily ship the locally converted model with the recipe and
# replace it with an online source when NXP makes one available.
SRC_URI = " \
    ${NXP_NNSTREAMER_EXAMPLES_SRC};branch=${SRCBRANCH} \
    ${NXP_DEMO_ASSETS_URL}/mobilenet_v1_1.0_224_quant_uint8_float32.tflite;downloadfilename=mobilenet_v1_1.0_224_quant_uint8_float32.tflite;name=classification_cpu_model \
    ${NXP_DEMO_ASSETS_URL}/mobilenet_v1_1.0_224_quant_uint8_float32_neutron.tflite;downloadfilename=mobilenet_v1_1.0_224_quant_uint8_float32_neutron.tflite;name=classification_model \
    ${NXP_DEMO_ASSETS_URL}/ssdlite_mobilenet_v2_coco_quant_uint8_float32_no_postprocess.tflite;downloadfilename=ssdlite_mobilenet_v2_coco_quant_uint8_float32_no_postprocess.tflite;name=detection_cpu_model \
    ${NXP_DEMO_ASSETS_URL}/ssdlite_mobilenet_v2_coco_quant_uint8_float32_no_postprocess_neutron.tflite;downloadfilename=ssdlite_mobilenet_v2_coco_quant_uint8_float32_no_postprocess_neutron.tflite;name=detection_model \
    ${NXP_DEMO_ASSETS_URL}/ultraface_slim_uint8_float32.tflite;downloadfilename=ultraface_slim_uint8_float32.tflite;name=face_detection_cpu_model \
    ${NXP_DEMO_ASSETS_URL}/ultraface_slim_uint8_float32_neutron.tflite;downloadfilename=ultraface_slim_uint8_float32_neutron.tflite;name=face_detection_model \
    ${NXP_DEMO_ASSETS_URL}/labels_mobilenet_quant_v1_224.txt;downloadfilename=labels_mobilenet_quant_v1_224.txt;name=classification_labels \
    ${NXP_DEMO_ASSETS_URL}/coco_labels_list.txt;downloadfilename=coco_labels_list.txt;name=detection_labels \
    ${NXP_DEMO_ASSETS_URL}/box_priors.txt;downloadfilename=box_priors.txt;name=detection_boxes \
    ${NXP_VISION_MODEL_ZOO_URL}/nxp_eiq_vision_model_zoo_v1.0.tgz;name=facenet_model_zoo;subdir=facenet-model-zoo \
    file://facenet512_uint8_imx95.tflite \
    file://0001-support-OS08A20-camera-with-libcamera.patch \
    file://0002-allow-fullscreen-Wayland-output.patch \
    file://0003-support-browser-output.patch \
    file://0004-preserve-face-overlay-dimensions.patch \
    file://0005-register-face-names-from-browser.patch \
    file://0006-detect-soc-without-hostname.patch \
    file://face_enrollment.py \
    file://demo_stream.py \
    file://launch_nxp_npu_demo.sh \
"

SRC_URI[classification_cpu_model.sha256sum] = "6630eb4698e14d4fc872b0f12800dca0fad4ce1c0064cba01556a19b53394d47"
SRC_URI[classification_model.sha256sum] = "a4d15d923469bbaf3c173625135ef7cfa83212af821085df35969b576031bb55"
SRC_URI[detection_cpu_model.sha256sum] = "57be64bb63010a22ad46758c3f0f61fb02362e896d188a314cf23e1188fbaccd"
SRC_URI[detection_model.sha256sum] = "13f2da71c9f9978d6780d83b682118d23258b0cea4c0b62d6a00c48a53637527"
SRC_URI[face_detection_cpu_model.sha256sum] = "6d47a446337a9d9d10fa16d4133e976c1d56d84b4a46225ba60352e6fab0d3dd"
SRC_URI[face_detection_model.sha256sum] = "1d1c97369b6b6d4f1a993e9764d1dc0121ce33c32481331ad32ac47d40e32fa9"
SRC_URI[classification_labels.sha256sum] = "536feacc519de3d418de26b2effb4d75694a8c4c0063e36499a46fa8061e2da9"
SRC_URI[detection_labels.sha256sum] = "c7e79c855f73cbba9f33d649d60e1676eb0a974021a41696d1ac0d4b7f7e0211"
SRC_URI[detection_boxes.sha256sum] = "e4e4e6e43a9a8dbedffc7e5902c6ee97c631526234a456bfdb1b1d011d367aa9"
SRC_URI[facenet_model_zoo.sha256sum] = "043f671d824e6c08b16f05586c3b99e566e994d525aba906fbe15d3670819b10"

EXAMPLES_DIR = "/opt/${BPN}"

RDEPENDS:${PN} = " \
    bash \
    coreutils \
    gstreamer1.0-plugins-good-cairo \
    gstreamer1.0-plugins-good-jpeg \
    libcamera \
    libcamera-gst \
    nnstreamer \
    nnstreamer-tensorflow-lite \
    python3-core \
    python3-json \
    python3-numpy \
    python3-pycairo \
    python3-pygobject \
    tensorflow-lite \
    tensorflow-lite-neutron-delegate \
    v4l-utils \
"

do_configure[noexec] = "1"
do_compile[noexec] = "1"

do_install() {
    # Install only the demos supported by this integration. Other upstream
    # tasks do not yet have integrated and validated Neutron models.
    install -d \
        ${D}${EXAMPLES_DIR}/common/python \
        ${D}${EXAMPLES_DIR}/tasks/classification \
        ${D}${EXAMPLES_DIR}/tasks/object-detection \
        ${D}${EXAMPLES_DIR}/tasks/face-processing/common \
        ${D}${EXAMPLES_DIR}/tasks/face-processing/face-detection \
        ${D}${EXAMPLES_DIR}/tasks/face-processing/face-recognition

    install -m 0755 \
        ${S}/common/common_utils.sh \
        ${D}${EXAMPLES_DIR}/common/
    cp -R --no-preserve=ownership \
        ${S}/common/python/imxpy \
        ${D}${EXAMPLES_DIR}/common/python/
    install -m 0755 ${UNPACKDIR}/demo_stream.py \
        ${D}${EXAMPLES_DIR}/common/python/
    install -m 0644 ${UNPACKDIR}/face_enrollment.py \
        ${D}${EXAMPLES_DIR}/common/python/

    install -m 0755 \
        ${S}/tasks/classification/classification_utils.sh \
        ${S}/tasks/classification/example_classification_mobilenet_v1_tflite.sh \
        ${D}${EXAMPLES_DIR}/tasks/classification/
    install -m 0755 \
        ${S}/tasks/object-detection/detection_utils.sh \
        ${S}/tasks/object-detection/example_detection_mobilenet_ssd_v2_tflite.sh \
        ${D}${EXAMPLES_DIR}/tasks/object-detection/
    install -m 0644 \
        ${S}/tasks/face-processing/common/facedetectpipe.py \
        ${S}/tasks/face-processing/common/facenet.py \
        ${S}/tasks/face-processing/common/ultraface.py \
        ${D}${EXAMPLES_DIR}/tasks/face-processing/common/
    install -m 0755 \
        ${S}/tasks/face-processing/face-detection/example_face_detection_tflite.py \
        ${D}${EXAMPLES_DIR}/tasks/face-processing/face-detection/
    install -m 0755 \
        ${S}/tasks/face-processing/face-recognition/example_face_recognition_tflite.py \
        ${D}${EXAMPLES_DIR}/tasks/face-processing/face-recognition/

    # Install launchers used by the ConnectCore demo web interface.
    install -d ${D}${sysconfdir}/demos/scripts
    install -m 0755 \
        ${UNPACKDIR}/launch_nxp_npu_demo.sh \
        ${D}${sysconfdir}/demos/scripts/
    sed -i -e "s|@WAYLAND_DISPLAY@|${WAYLAND_DISPLAY}|g" \
        ${D}${sysconfdir}/demos/scripts/launch_nxp_npu_demo.sh
    for demo in image_classification object_detection face_detection face_recognition; do
        ln -sf launch_nxp_npu_demo.sh \
            ${D}${sysconfdir}/demos/scripts/launch_nxp_npu_demo_${demo}.sh
    done

    install -d \
        ${D}${EXAMPLES_DIR}/downloads/models/classification \
        ${D}${EXAMPLES_DIR}/downloads/models/object-detection \
        ${D}${EXAMPLES_DIR}/downloads/models/face-processing

    install -m 0644 \
        ${UNPACKDIR}/mobilenet_v1_1.0_224_quant_uint8_float32.tflite \
        ${D}${EXAMPLES_DIR}/downloads/models/classification/
    install -m 0644 \
        ${UNPACKDIR}/mobilenet_v1_1.0_224_quant_uint8_float32_neutron.tflite \
        ${D}${EXAMPLES_DIR}/downloads/models/classification/mobilenet_v1_1.0_224_quant_uint8_float32_imx95.tflite
    install -m 0644 \
        ${UNPACKDIR}/labels_mobilenet_quant_v1_224.txt \
        ${D}${EXAMPLES_DIR}/downloads/models/classification/

    install -m 0644 \
        ${UNPACKDIR}/ssdlite_mobilenet_v2_coco_quant_uint8_float32_no_postprocess.tflite \
        ${D}${EXAMPLES_DIR}/downloads/models/object-detection/
    install -m 0644 \
        ${UNPACKDIR}/ssdlite_mobilenet_v2_coco_quant_uint8_float32_no_postprocess_neutron.tflite \
        ${D}${EXAMPLES_DIR}/downloads/models/object-detection/ssdlite_mobilenet_v2_coco_quant_uint8_float32_no_postprocess_imx95.tflite
    install -m 0644 \
        ${UNPACKDIR}/coco_labels_list.txt \
        ${UNPACKDIR}/box_priors.txt \
        ${D}${EXAMPLES_DIR}/downloads/models/object-detection/

    install -m 0644 \
        ${UNPACKDIR}/ultraface_slim_uint8_float32.tflite \
        ${D}${EXAMPLES_DIR}/downloads/models/face-processing/
    install -m 0644 \
        ${UNPACKDIR}/ultraface_slim_uint8_float32_neutron.tflite \
        ${D}${EXAMPLES_DIR}/downloads/models/face-processing/ultraface_slim_uint8_float32_imx95.tflite
    install -m 0644 \
        ${UNPACKDIR}/facenet-model-zoo/tasks/face-recognition/facenet512/facenet512_uint8.tflite \
        ${D}${EXAMPLES_DIR}/downloads/models/face-processing/
    install -m 0644 \
        ${UNPACKDIR}/facenet512_uint8_imx95.tflite \
        ${D}${EXAMPLES_DIR}/downloads/models/face-processing/
}

FILES:${PN} += " \
    ${EXAMPLES_DIR} \
    ${sysconfdir}/demos/scripts/* \
"

PACKAGE_ARCH = "${MACHINE_ARCH}"
COMPATIBLE_MACHINE = "(ccimx95)"
