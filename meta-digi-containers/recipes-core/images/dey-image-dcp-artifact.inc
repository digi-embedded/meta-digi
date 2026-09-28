#
# Copyright (C) 2026, Digi International Inc.
#
########################
# Unified artifact bundles
########################
do_clean_old_container_artifacts() {
    if [ "${RM_OLD_IMAGE}" != "1" ]; then
        exit 0
    fi

    primary_device_type="$(DEVICE_TYPES_JSON="${CONTAINER_DEVICE_TYPES_JSON}" python3 -c 'import json, os; data = json.loads(os.environ["DEVICE_TYPES_JSON"]); print(data[0])' 2>/dev/null)"
    if [ -z "${primary_device_type}" ]; then
        bbfatal "Unable to determine primary device type from CONTAINER_DEVICE_TYPES_JSON=${CONTAINER_DEVICE_TYPES_JSON}"
    fi

    for runtime in lxc podman; do
        artifact_path="${DEPLOY_DIR_IMAGE}/${DCP_NAME}-${runtime}-${primary_device_type}.tar.gz"
        if [ "${runtime}" = "lxc" ]; then
            payload_path="${DEPLOY_DIR_IMAGE}/${LXC_OUTPUT_NAME}"
        else
            payload_path="${DEPLOY_DIR_IMAGE}/${PODMAN_OUTPUT_NAME}"
        fi

        if [ ! -f "${payload_path}" ] && [ -f "${artifact_path}" ]; then
            bbnote "Preserving old ${runtime} artifact for payload recovery: ${artifact_path}"
            continue
        fi

        bbnote "Removing old ${runtime} container artifact ${artifact_path}"
        rm -f "${artifact_path}"
    done
}

do_image_container_artifacts() {
    lxc_bundle="${DEPLOY_DIR_IMAGE}/${LXC_OUTPUT_NAME}"
    podman_archive="${DEPLOY_DIR_IMAGE}/${PODMAN_OUTPUT_NAME}"
    template_dir="${CONTAINER_ARTIFACT_TEMPLATE_DIR}"
    default_template_dir="${CONTAINER_DEFAULT_ARTIFACT_TEMPLATE_DIR}"
    generator_script="${THISDIR}/../../scripts/generate-dcp.py"
    image_prefix="${DEPLOY_DIR_IMAGE}/${IMAGE_NAME}"
    mkdir -p "${T}"
    export TMPDIR="${T}"
    workdir="$(mktemp -d "${T}/dey-image-dcp-artifact.XXXXXX")"
    cleanup_workdir() {
        rm -rf "${workdir}"
    }
    trap cleanup_workdir EXIT HUP INT TERM

    if [ -z "${template_dir}" ] && [ -d "${default_template_dir}" ]; then
        template_dir="${default_template_dir}"
        bbnote "Using default artifact template dir: ${default_template_dir}"
    fi

    primary_device_type="$(DEVICE_TYPES_JSON="${CONTAINER_DEVICE_TYPES_JSON}" python3 -c 'import json, os; data = json.loads(os.environ["DEVICE_TYPES_JSON"]); print(data[0])' 2>/dev/null)"
    if [ -z "${primary_device_type}" ]; then
        bbfatal "Unable to determine primary device type from CONTAINER_DEVICE_TYPES_JSON=${CONTAINER_DEVICE_TYPES_JSON}"
    fi

    recover_payload() {
        artifact="$1"
        member="$2"
        output="$3"

        if [ ! -f "${artifact}" ]; then
            return 1
        fi

        bbnote "Recovering ${member} from existing artifact ${artifact}"
        tar -xzf "${artifact}" -O "${member}" > "${output}"
        if [ ! -s "${output}" ]; then
            bbfatal "Unable to recover ${member} from ${artifact}"
        fi
    }

    if [ ! -f "${lxc_bundle}" ]; then
        lxc_artifact="${DEPLOY_DIR_IMAGE}/${DCP_NAME}-lxc-${primary_device_type}.tar.gz"
        recovered_lxc_bundle="${workdir}/${LXC_OUTPUT_NAME}"
        if recover_payload "${lxc_artifact}" \
                "payload/${LXC_OUTPUT_NAME}" "${recovered_lxc_bundle}"; then
            lxc_bundle="${recovered_lxc_bundle}"
        else
            bbfatal "Expected LXC bundle not found: ${lxc_bundle}"
        fi
    fi
    if [ ! -f "${podman_archive}" ]; then
        podman_artifact="${DEPLOY_DIR_IMAGE}/${DCP_NAME}-podman-${primary_device_type}.tar.gz"
        recovered_podman_archive="${workdir}/${PODMAN_OUTPUT_NAME}"
        if recover_payload "${podman_artifact}" \
                "payload/image.tar" "${recovered_podman_archive}"; then
            podman_archive="${recovered_podman_archive}"
        else
            bbfatal "Expected Podman archive not found: ${podman_archive}"
        fi
    fi

    compose_podman_create_args() {
        base_args="$1"

        if [ -n "${CONTAINER_INIT_MANAGER}" ] && [ -n "${CONTAINER_INIT_SCRIPT}" ]; then
            entrypoint_json="[\"${CONTAINER_INIT_MANAGER}\",\"${CONTAINER_INIT_SCRIPT}\"]"
            if [ -n "${base_args}" ]; then
                printf "%s --entrypoint '%s'" "${base_args}" "${entrypoint_json}"
            else
                printf "%s" "--entrypoint '${entrypoint_json}'"
            fi
            return 0
        fi

        printf '%s' "${base_args}"
    }

    write_input_manifest() {
        runtime="$1"
        manifest_path="$2"
        create_args="$3"
        build_id="$4"
        main_package="$5"
        main_package_version="$6"
        PACKAGE_ID="${DCP_NAME}" \
        FRIENDLY_NAME="${CONTAINER_FRIENDLY_NAME}" \
        VERSION="${CONTAINER_ARTIFACT_VERSION}" \
        RUNTIME="${runtime}" \
        CREATE_ARGS="${create_args}" \
        AUTOSTART="${CONTAINER_AUTOSTART}" \
        MONITOR="${CONTAINER_MONITOR}" \
        DRM_ENABLED="${CONTAINER_DRM_ENABLED}" \
        DRM_STATS_SAMPLE_INTERVAL="${CONTAINER_DRM_STATS_SAMPLE_INTERVAL}" \
        DRM_STATS_LIST_OF_METRICS="${CONTAINER_DRM_STATS_LIST_OF_METRICS}" \
        RESTART_ENABLED="${CONTAINER_RESTART_ENABLED}" \
        RESTART_MAX_RETRIES="${CONTAINER_RESTART_MAX_RETRIES}" \
        RESTART_WINDOW="${CONTAINER_RESTART_WINDOW}" \
        RESTART_RETRY_DELAY="${CONTAINER_RESTART_RETRY_DELAY}" \
        DEVICE_TYPES_JSON="${CONTAINER_DEVICE_TYPES_JSON}" \
        FIRMWARE_VERSIONS="${CONTAINER_FIRMWARE_VERSIONS}" \
        BUILD_ID="${build_id}" \
        DESCRIPTION="${CONTAINER_ARTIFACT_DESCRIPTION}" \
        LABELS_JSON="${CONTAINER_ARTIFACT_LABELS_JSON}" \
        MAIN_PACKAGE="${main_package}" \
        MAIN_PACKAGE_VERSION="${main_package_version}" \
        python3 -c 'import json, os, sys; \
parse_bool = lambda name: os.environ[name].strip().lower() == "true"; \
labels = json.loads(os.environ["LABELS_JSON"]); \
main_package = os.environ["MAIN_PACKAGE"]; \
main_package_version = os.environ["MAIN_PACKAGE_VERSION"]; \
labels.update({"main_package": main_package, "main_package_version": main_package_version} if main_package else {}); \
payload = {"package_id": os.environ["PACKAGE_ID"], "friendly_name": os.environ["FRIENDLY_NAME"], "version": os.environ["VERSION"], "runtime": os.environ["RUNTIME"], "registration_defaults": {"autostart": parse_bool("AUTOSTART"), "monitor": parse_bool("MONITOR"), "drm": {"enabled": parse_bool("DRM_ENABLED"), "stats_sample_interval_s": int(os.environ["DRM_STATS_SAMPLE_INTERVAL"]), "stats_list_of_metrics": json.loads(os.environ["DRM_STATS_LIST_OF_METRICS"])}, "restart": {"enabled": parse_bool("RESTART_ENABLED"), "max_retries": int(os.environ["RESTART_MAX_RETRIES"]), "window": int(os.environ["RESTART_WINDOW"]), "retry_delay": int(os.environ["RESTART_RETRY_DELAY"]) } }, "device_types": json.loads(os.environ["DEVICE_TYPES_JSON"]), "firmware_versions": os.environ["FIRMWARE_VERSIONS"], "build_id": os.environ["BUILD_ID"], "description": os.environ["DESCRIPTION"], "labels": labels}; \
create_args = os.environ["CREATE_ARGS"].strip(); \
payload.update({"create_args": create_args} if create_args else {}); \
open(sys.argv[1], "w", encoding="utf-8").write(json.dumps(payload, indent=2) + "\n")' \
        "${manifest_path}"
    }

    create_artifact_bundle() {
        runtime="$1"
        src_payload="$2"
        create_args="$3"
        manifest_path="${workdir}/${runtime}-manifest.json"
        readme_arg=""
        changelog_arg=""
        if [ "${runtime}" = "podman" ]; then
            create_args="$(compose_podman_create_args "${create_args}")"
        fi

        build_id="${CONTAINER_ARTIFACT_BUILD_ID}"
        if [ -z "${build_id}" ]; then
            if command -v git >/dev/null 2>&1; then
                build_id="$(git -C "${META_DIGI_REPO_DIR}" rev-parse HEAD 2>/dev/null || true)"
            fi
        fi

        main_package="${CONTAINER_MAIN_PACKAGE}"
        main_package_version=""
        if [ -n "${main_package}" ]; then
            package_data="${PKGDATA_DIR}/runtime/${main_package}"
            if [ ! -f "${package_data}" ]; then
                bbnote "Package data not found for ${main_package}; omitting main package labels"
                main_package=""
            else
                main_package_version="$(sed -n 's/^PKGV: //p' "${package_data}")"
                if [ -z "${main_package_version}" ]; then
                    bbnote "PKGV not found for ${main_package}; using unknown version"
                    main_package_version="unknown"
                fi
            fi
        fi

        write_input_manifest "${runtime}" "${manifest_path}" "${create_args}" \
            "${build_id}" "${main_package}" "${main_package_version}"

        if [ -n "${template_dir}" ] && [ ! -d "${template_dir}" ]; then
            bbfatal "CONTAINER_ARTIFACT_TEMPLATE_DIR does not exist: ${template_dir}"
        fi
        if [ -f "${template_dir}/metadata/README.txt" ]; then
            readme_arg="--readme ${template_dir}/metadata/README.txt"
        fi
        if [ -f "${template_dir}/metadata/changelog.txt" ]; then
            changelog_arg="--changelog ${template_dir}/metadata/changelog.txt"
        fi

        generated_output="$(python3 "${generator_script}" \
            --manifest "${manifest_path}" \
            --payload "${src_payload}" \
            --output-dir "${DEPLOY_DIR_IMAGE}" \
            ${readme_arg} \
            ${changelog_arg})"

        generated_output="$(printf '%s' "${generated_output}" | tail -n 1)"
        if [ ! -s "${generated_output}" ]; then
            bbfatal "Container artifact bundle not generated correctly: ${generated_output}"
        fi

        bbnote "Container ${runtime} artifact ready: ${generated_output}"
    }

    if [ ! -f "${generator_script}" ]; then
        bbfatal "Expected DCP generator script not found: ${generator_script}"
    fi

    create_artifact_bundle "lxc" "${lxc_bundle}" ""
    create_artifact_bundle "podman" "${podman_archive}" "${CONTAINER_CREATE_ARGS_PODMAN}"

    bbnote "Removing intermediate container artifacts from this build..."
    rm -f "${lxc_bundle}" "${podman_archive}"
    # Keep the rootfs tarball: do_image_lxc_bundle must be able to rerun when
    # its configuration changes without rebuilding the unchanged rootfs.
    rm -f "${image_prefix}.rootfs-oci.tar" "${image_prefix}.rootfs-oci-dir.tar"
    rm -rf "${image_prefix}.rootfs-oci"
}

addtask clean_old_container_artifacts after do_image_lxc_bundle do_image_podman_archive before do_image_container_artifacts
addtask image_container_artifacts after do_image_lxc_bundle do_image_podman_archive before do_build
