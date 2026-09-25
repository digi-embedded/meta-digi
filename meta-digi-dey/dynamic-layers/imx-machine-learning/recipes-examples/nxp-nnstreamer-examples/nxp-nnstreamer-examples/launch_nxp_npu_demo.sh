#!/bin/sh
#===============================================================================
#
#  Copyright (C) 2026, Digi International Inc.
#
#  This program is free software; you can redistribute it and/or modify it
#  under the terms of the GNU General Public License version 2 as published by
#  the Free Software Foundation.
#
#
#  !Description: Launch script for NXP NNStreamer NPU demos
#
#===============================================================================

readonly DEMOS_DIR="/opt/nxp-nnstreamer-examples"
readonly DEFAULT_DEMO="object_detection"

export DISPLAY=":0.0"
export WAYLAND_DISPLAY="@WAYLAND_DISPLAY@"
export BACKEND="NPU"
export CAMERA_WIDTH="1920"
export CAMERA_HEIGHT="1080"
export CAMERA_FPS="10"
export WAYLANDSINK_FULLSCREEN="${WAYLANDSINK_FULLSCREEN:-true}"
if [ "${NPU_DEMO_BROWSER:-0}" = "1" ]; then
    export GST_LAUNCH="${DEMOS_DIR}/common/python/demo_stream.py"
fi

wait_for_wayland() {
    count=20

    while [ "${count}" -gt 0 ]; do
        for runtime_dir in /run/user/0 /run; do
            if [ -S "${runtime_dir}/${WAYLAND_DISPLAY}" ]; then
                export XDG_RUNTIME_DIR="${runtime_dir}"
                return 0
            fi
        done

        sleep 1
        count=$((count - 1))
    done

    echo "Wayland socket '${WAYLAND_DISPLAY}' is not available" >&2
    return 1
}

configure_camera() {
    export LIBCAMERA_PIPELINES_MATCH_LIST="nxp/neo,imx8-isi,simple"
    CAMERA_DEVICE="$(cam -l 2>/dev/null | sed -n '/os08a20/ s/.*(\(.*\)).*/\1/p' | head -n 1)"

    if [ -n "${CAMERA_DEVICE}" ]; then
        export CAMERA_BACKEND="libcamera"
        export CAMERA_DEVICE
        return 0
    fi

    # Fall back to the first capture node exposed by a USB Video Class camera.
    for video_class in /sys/class/video4linux/video*; do
        [ -e "${video_class}" ] || continue
        driver="$(readlink -f "${video_class}/device/driver")"
        [ "${driver##*/}" = "uvcvideo" ] || continue

        device="/dev/${video_class##*/}"
        if v4l2-ctl --device="${device}" --get-fmt-video >/dev/null 2>&1; then
            export CAMERA_BACKEND="v4l2"
            export CAMERA_DEVICE="${device}"
            export CAMERA_WIDTH="640"
            export CAMERA_HEIGHT="480"
            return 0
        fi
    done

    echo "No NXP EXPI-OS08A20 or USB camera was found" >&2
    return 1
}

demo="${DEFAULT_DEMO}"
demo_from_name="$(basename "${0}" | sed -n 's/^launch_nxp_npu_demo_\(.*\)\.sh$/\1/p')"
if [ -n "${1}" ]; then
    demo="${1}"
elif [ -n "${demo_from_name}" ]; then
    demo="${demo_from_name}"
fi

wait_for_wayland || exit 1
configure_camera || exit 1
cd "${DEMOS_DIR}" || exit 1

case "${demo}" in
    image_classification)
        ./tasks/classification/example_classification_mobilenet_v1_tflite.sh
        ;;
    object_detection)
        ./tasks/object-detection/example_detection_mobilenet_ssd_v2_tflite.sh
        ;;
    face_detection)
        ./tasks/face-processing/face-detection/example_face_detection_tflite.py \
            --camera_device "${CAMERA_DEVICE}" \
            --video_dims "${CAMERA_WIDTH}" "${CAMERA_HEIGHT}" \
            --fps "${CAMERA_FPS}"
        ;;
    face_recognition)
        ./tasks/face-processing/face-recognition/example_face_recognition_tflite.py \
            --camera_device "${CAMERA_DEVICE}" \
            --video_dims "${CAMERA_WIDTH}" "${CAMERA_HEIGHT}" \
            --fps "${CAMERA_FPS}"
        ;;
    *)
        echo "Unsupported NPU demo: ${demo}" >&2
        exit 1
        ;;
esac
