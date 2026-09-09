# Copyright (C) 2026, Digi International Inc.

SUMMARY = "Wazuh endpoint security agent"
DESCRIPTION = "Wazuh endpoint security agent for DEY"
HOMEPAGE = "https://wazuh.com/"

LICENSE = "GPL-2.0-only"
LIC_FILES_CHKSUM = "file://LICENSE;md5=522ae3a9266aa0b86a5f314c85dbb560"

SRC_URI = " \
    git://github.com/wazuh/wazuh.git;protocol=https;nobranch=1 \
    file://0001-wazuh-control-use-portable-pid-check.patch \
    file://0002-build-honor-toolchain-flags.patch \
    file://wazuh-agent.tmpfiles \
"
SRCREV = "a42268a27c555d9348d5598fb8751eaf4c8e9024"

require wazuh-deps-54.inc

inherit cmake systemd update-rc.d useradd

DEPENDS = "patchelf-native"
RDEPENDS:${PN} += "${VIRTUAL-RUNTIME_base-utils} util-linux-last"

WAZUH_HOME = "${localstatedir}/ossec"
WAZUH_MANAGER ?= "127.0.0.1"
WAZUH_AGENT_PROFILE ?= "dey"

# Upstream maps armv7l to its official arm32 dependency bundle.  Keep these
# values explicit so the build does not depend on the build host's uname.
WAZUH_UNAME_M = "armv7l"
WAZUH_UNAME_M:aarch64 = "aarch64"

# Keep the ordering used by upstream wazuh-control.  The script reverses this
# list when starting the processes.
WAZUH_DAEMONS = "wazuh-modulesd wazuh-logcollector wazuh-syscheckd wazuh-agentd wazuh-execd"

SYSTEMD_SERVICE:${PN} = "wazuh-agent.service"
SYSTEMD_AUTO_ENABLE ?= "enable"

INITSCRIPT_NAME = "wazuh-agent"
INITSCRIPT_PARAMS = "defaults 95 10"

USERADD_PACKAGES = "${PN}"
GROUPADD_PARAM:${PN} = "--system wazuh"
USERADD_PARAM:${PN} = "--system --home-dir ${WAZUH_HOME} --no-create-home --shell /sbin/nologin --gid wazuh wazuh"

# Wazuh's official arm32 archive contains prebuilt static libraries that use
# legacy time32 glibc symbols.  The resulting agent is compatible with glibc,
# but those library code paths do not gain Yocto's Y2038-safe time64 ABI.
INSANE_SKIP:append:arm = " 32bit-time"

do_configure() {
    if ! grep -Fqx "DEPS_VERSION = ${WAZUH_DEPS_VERSION}" "${S}/src/Makefile"; then
        bbfatal "wazuh-deps-${WAZUH_DEPS_VERSION}.inc does not match the DEPS_VERSION required by Wazuh ${PV}"
    fi

    for dependency in ${WAZUH_EXTERNAL_DEPENDENCIES}; do
        if [ ! -d "${S}/src/external/${dependency}" ]; then
            bbfatal "Missing Wazuh dependency: ${dependency}"
        fi
    done
    if [ ! -f "${S}/src/shared_modules/http-request/CMakeLists.txt" ]; then
        bbfatal "Missing Wazuh http-request dependency"
    fi

    cmake_do_generate_toolchain_file
}

WAZUH_CMAKE_OPTS = " \
    -DCMAKE_TOOLCHAIN_FILE=${WORKDIR}/toolchain.cmake \
    -DCMAKE_BUILD_TYPE=Release \
"

# Let the upstream TARGET=agent rules own BUILD_AGENT and
# BUILD_CMAKE_PROJECTS so new agent components are picked up automatically.
# Override the complete archive/shared-library command instead of patching the
# upstream Makefile, which otherwise uses the build host's ar and ranlib.
do_compile() {
    wazuh_libstdcxx="$(${CXX} -print-file-name=libstdc++.so.6)"
    wazuh_libgcc_s="$(${CC} -print-file-name=libgcc_s.so.1)"
    [ -f "$wazuh_libstdcxx" ] || bbfatal "Cannot locate target libstdc++.so.6"
    [ -f "$wazuh_libgcc_s" ] || bbfatal "Cannot locate target libgcc_s.so.1"

    oe_runmake -C ${S}/src \
        TARGET=agent \
        uname_M=${WAZUH_UNAME_M} \
        CC="${CC}" \
        CXX="${CXX}" \
        AR="${AR}" \
        RANLIB="${RANLIB}" \
        OSSEC_SHARED="${CC} -shared ${LDFLAGS}" \
        OSSEC_LINK="${AR} -crus" \
        OSSEC_REMOVE_OBJECT="${AR} -d" \
        OSSEC_RANLIB="${RANLIB}" \
        STRIP_TOOL="${STRIP}" \
        LDFLAGS="${LDFLAGS}" \
        libstdc++_path="$wazuh_libstdcxx" \
        libgcc_s_path="$wazuh_libgcc_s" \
        CMAKE_OPTS="${WAZUH_CMAKE_OPTS}" \
        DISABLE_SYSC=no \
        DISABLE_CISCAT=no \
        USE_SELINUX=no
}

do_install() {
    install -d ${D}${WAZUH_HOME}/bin
    install -d ${D}${WAZUH_HOME}/lib
    install -d ${D}${WAZUH_HOME}/etc/shared
    install -d ${D}${WAZUH_HOME}/active-response/bin
    install -d ${D}${WAZUH_HOME}/ruleset/sca
    install -d ${D}${WAZUH_HOME}/logs/wazuh
    install -d ${D}${WAZUH_HOME}/queue/alerts
    install -d ${D}${WAZUH_HOME}/queue/diff
    install -d ${D}${WAZUH_HOME}/queue/fim/db
    install -d ${D}${WAZUH_HOME}/queue/logcollector
    install -d ${D}${WAZUH_HOME}/queue/rids
    install -d ${D}${WAZUH_HOME}/queue/sockets
    install -d ${D}${WAZUH_HOME}/queue/syscollector/db
    install -d ${D}${WAZUH_HOME}/tmp
    install -d ${D}${WAZUH_HOME}/var/incoming
    install -d ${D}${WAZUH_HOME}/var/run
    install -d ${D}${WAZUH_HOME}/var/selinux
    install -d ${D}${WAZUH_HOME}/var/upgrade
    # State directory used by native wazuh-modulesd modules such as
    # Syscollector.  The optional Python wodles are not part of this package.
    install -d ${D}${WAZUH_HOME}/var/wodles
    install -d ${D}${WAZUH_HOME}/backup

    install -m 0750 \
        ${S}/src/wazuh-agentd \
        ${S}/src/wazuh-logcollector \
        ${S}/src/wazuh-execd \
        ${S}/src/wazuh-modulesd \
        ${S}/src/agent-auth \
        ${S}/src/manage_agents \
        ${D}${WAZUH_HOME}/bin/
    install -m 0750 ${S}/src/init/wazuh-client.sh ${D}${WAZUH_HOME}/bin/wazuh-control
    install -m 0750 ${S}/src/syscheckd/build/bin/wazuh-syscheckd ${D}${WAZUH_HOME}/bin/

    # Adapt only the installed copy.  No Wazuh source file is patched.
    sed -i 's|^DAEMONS=.*|DAEMONS="${WAZUH_DAEMONS}"|' \
        ${D}${WAZUH_HOME}/bin/wazuh-control

    install -m 0750 ${S}/src/libwazuhext.so ${D}${WAZUH_HOME}/lib/
    install -m 0750 ${S}/src/libwazuhshared.so ${D}${WAZUH_HOME}/lib/
    install -m 0750 ${S}/src/shared_modules/dbsync/build/lib/libdbsync.so ${D}${WAZUH_HOME}/lib/
    install -m 0750 ${S}/src/shared_modules/rsync/build/lib/librsync.so ${D}${WAZUH_HOME}/lib/
    install -m 0750 ${S}/src/syscheckd/build/lib/libfimdb.so ${D}${WAZUH_HOME}/lib/
    if [ -f ${S}/src/syscheckd/build/lib/libfimebpf.so ]; then
        install -m 0750 ${S}/src/syscheckd/build/lib/libfimebpf.so ${D}${WAZUH_HOME}/lib/
    fi
    if [ -f ${S}/src/external/libbpf-bootstrap/build/modern.bpf.o ]; then
        install -m 0640 ${S}/src/external/libbpf-bootstrap/build/modern.bpf.o ${D}${WAZUH_HOME}/lib/
    fi
    install -m 0750 ${S}/src/data_provider/build/lib/libsysinfo.so ${D}${WAZUH_HOME}/lib/
    install -m 0750 ${S}/src/wazuh_modules/syscollector/build/lib/libsyscollector.so ${D}${WAZUH_HOME}/lib/

    install -m 0440 ${S}/VERSION.json ${D}${WAZUH_HOME}/VERSION.json
    install -m 0640 ${S}/etc/internal_options.conf ${D}${WAZUH_HOME}/etc/
    install -m 0640 ${S}/etc/local_internal_options.conf ${D}${WAZUH_HOME}/etc/
    install -m 0640 ${S}/etc/wpk_root.pem ${D}${WAZUH_HOME}/etc/
    install -m 0660 ${S}/etc/ossec-agent.conf ${D}${WAZUH_HOME}/etc/ossec.conf

    config="${D}${WAZUH_HOME}/etc/ossec.conf"
    for expected in \
            "<address>IP</address>" \
            "<config-profile>debian, debian8</config-profile>" \
            "<system_audit>/var/ossec/etc/shared/cis_debian_linux_rcl.txt</system_audit>" \
            "<location>/var/log/auth.log</location>" \
            "<location>/var/log/syslog</location>"; do
        if [ "$(grep -Fc "$expected" "$config")" -ne 1 ]; then
            bbfatal "Unexpected upstream ossec-agent.conf: missing or duplicated '$expected'"
        fi
    done

    # Keep the upstream agent configuration and only adapt assumptions that do
    # not apply to DEY: its profile, manager address, Debian rootcheck policy,
    # and log files that do not exist on the target.
    sed -i \
        -e "s|<address>IP</address>|<address>${WAZUH_MANAGER}</address>|" \
        -e "s|<config-profile>debian, debian8</config-profile>|<config-profile>${WAZUH_AGENT_PROFILE}</config-profile>|" \
        -e '\|<system_audit>/var/ossec/etc/shared/cis_debian_linux_rcl.txt</system_audit>|d' \
        "$config"
    sed -i '/^  <localfile>$/{N;N;N;/<location>\/var\/log\/auth\.log<\/location>/d;/<location>\/var\/log\/syslog<\/location>/d;}' \
        "$config"

    # The source agent configuration does not include SCA because the official
    # installer appends this template.  Reuse that template instead of keeping
    # a local copy so the packaged configuration follows upstream.
    sca_template="${S}/etc/templates/config/generic/sca.template"
    if [ "$(grep -Fc '<sca>' "$config")" -ne 0 ] || \
            [ "$(grep -Fc '</ossec_config>' "$config")" -ne 1 ] || \
            [ "$(grep -Fc '<sca>' "$sca_template")" -ne 1 ] || \
            [ "$(grep -Fc '</sca>' "$sca_template")" -ne 1 ]; then
        bbfatal "Unexpected Wazuh SCA configuration template"
    fi
    awk -v sca_template="$sca_template" '
        /<\/ossec_config>/ {
            while ((getline line < sca_template) > 0)
                print line
            close(sca_template)
        }
        { print }
    ' "$config" > "${config}.with-sca"
    install -m 0660 "${config}.with-sca" "$config"
    rm "${config}.with-sca"

    grep -Fq "<address>${WAZUH_MANAGER}</address>" "$config" || \
        bbfatal "Failed to set the Wazuh manager address in ossec.conf"
    grep -Fq "<config-profile>${WAZUH_AGENT_PROFILE}</config-profile>" "$config" || \
        bbfatal "Failed to set the Wazuh agent profile in ossec.conf"
    [ "$(grep -Fc '<sca>' "$config")" -eq 1 ] || \
        bbfatal "Failed to enable SCA in ossec.conf"
    for removed in "cis_debian_linux_rcl.txt" "/var/log/auth.log" "/var/log/syslog"; do
        if grep -Fq "$removed" "$config"; then
            bbfatal "Failed to remove unsupported DEY setting '$removed' from ossec.conf"
        fi
    done

    touch ${D}${WAZUH_HOME}/etc/client.keys
    chmod 0640 ${D}${WAZUH_HOME}/etc/client.keys

    install -m 0660 ${S}/ruleset/rootcheck/db/*.txt ${D}${WAZUH_HOME}/etc/shared/
    install -m 0640 ${S}/src/wazuh_modules/syscollector/norm_config.json \
        ${D}${WAZUH_HOME}/queue/syscollector/
    install -m 0640 ${S}/ruleset/sca/generic/sca_distro_independent_linux.yml \
        ${D}${WAZUH_HOME}/ruleset/sca/

    install -m 0750 ${S}/src/active-response/*.sh ${D}${WAZUH_HOME}/active-response/bin/
    for response in default-firewall-drop disable-account firewalld-drop host-deny \
                    ip-customblock ipfw kaspersky npf pf restart-wazuh route-null \
                    wazuh-slack; do
        install -m 0750 ${S}/src/$response ${D}${WAZUH_HOME}/active-response/bin/
    done

    touch ${D}${WAZUH_HOME}/logs/ossec.log
    touch ${D}${WAZUH_HOME}/logs/ossec.json
    touch ${D}${WAZUH_HOME}/logs/active-responses.log
    chmod 0660 ${D}${WAZUH_HOME}/logs/*.log ${D}${WAZUH_HOME}/logs/ossec.json

    # Wazuh's private libraries are not installed in the system library path.
    # Replace any build-directory RUNPATH and add one when upstream omitted it.
    for binary in ${D}${WAZUH_HOME}/bin/*; do
        if ${READELF} -h "$binary" >/dev/null 2>&1; then
            patchelf --set-rpath '$ORIGIN/../lib' "$binary"
            [ "$(patchelf --print-rpath "$binary")" = '$ORIGIN/../lib' ] || \
                bbfatal "Failed to set RUNPATH on $binary"
        fi
    done
    for library in ${D}${WAZUH_HOME}/lib/*.so; do
        if ${READELF} -h "$library" >/dev/null 2>&1; then
            patchelf --set-rpath '$ORIGIN' "$library"
            [ "$(patchelf --print-rpath "$library")" = '$ORIGIN' ] || \
                bbfatal "Failed to set RUNPATH on $library"
        fi
    done

    # Package the initial ownership and modes instead of relying on
    # systemd-tmpfiles.  This is required on SysV targets and also lets
    # tmpfiles.d restore the same state when a systemd target has volatile
    # storage below /var.
    chown -R root:wazuh ${D}${WAZUH_HOME}
    chown -R wazuh:wazuh \
        ${D}${WAZUH_HOME}/logs \
        ${D}${WAZUH_HOME}/queue
    chmod 0750 \
        ${D}${WAZUH_HOME} \
        ${D}${WAZUH_HOME}/active-response \
        ${D}${WAZUH_HOME}/active-response/bin \
        ${D}${WAZUH_HOME}/backup \
        ${D}${WAZUH_HOME}/bin \
        ${D}${WAZUH_HOME}/lib \
        ${D}${WAZUH_HOME}/logs/wazuh \
        ${D}${WAZUH_HOME}/queue \
        ${D}${WAZUH_HOME}/queue/diff \
        ${D}${WAZUH_HOME}/queue/fim \
        ${D}${WAZUH_HOME}/queue/fim/db \
        ${D}${WAZUH_HOME}/queue/logcollector \
        ${D}${WAZUH_HOME}/queue/rids \
        ${D}${WAZUH_HOME}/queue/syscollector \
        ${D}${WAZUH_HOME}/queue/syscollector/db \
        ${D}${WAZUH_HOME}/ruleset \
        ${D}${WAZUH_HOME}/ruleset/sca \
        ${D}${WAZUH_HOME}/var
    chmod 0770 \
        ${D}${WAZUH_HOME}/etc \
        ${D}${WAZUH_HOME}/etc/shared \
        ${D}${WAZUH_HOME}/logs \
        ${D}${WAZUH_HOME}/queue/alerts \
        ${D}${WAZUH_HOME}/queue/sockets \
        ${D}${WAZUH_HOME}/var/incoming \
        ${D}${WAZUH_HOME}/var/run \
        ${D}${WAZUH_HOME}/var/selinux \
        ${D}${WAZUH_HOME}/var/upgrade \
        ${D}${WAZUH_HOME}/var/wodles
    chmod 1770 ${D}${WAZUH_HOME}/tmp

    install -d ${D}${systemd_system_unitdir}
    install -m 0644 ${S}/src/init/templates/wazuh-agent.service \
        ${D}${systemd_system_unitdir}/wazuh-agent.service
    sed -i "s|/usr/bin/env WAZUH_HOME_TMP|${WAZUH_HOME}|g" \
        ${D}${systemd_system_unitdir}/wazuh-agent.service

    # Reuse Wazuh's upstream SysV wrapper for DEY platforms that do not use
    # systemd, such as CC6UL.  Adapt only its installation prefix.
    install -d ${D}${sysconfdir}/init.d
    install -m 0755 ${S}/src/init/templates/ossec-hids-debian.init \
        ${D}${sysconfdir}/init.d/wazuh-agent
    sed -i "s|WAZUH_HOME_TMP|${WAZUH_HOME}|g" \
        ${D}${sysconfdir}/init.d/wazuh-agent

    install -d ${D}${nonarch_libdir}/tmpfiles.d
    install -m 0644 ${UNPACKDIR}/wazuh-agent.tmpfiles \
        ${D}${nonarch_libdir}/tmpfiles.d/wazuh-agent.conf
}

FILES:${PN} += " \
    ${WAZUH_HOME} \
    ${nonarch_libdir}/tmpfiles.d/wazuh-agent.conf \
"

CONFFILES:${PN} = " \
    ${WAZUH_HOME}/etc/client.keys \
    ${WAZUH_HOME}/etc/local_internal_options.conf \
    ${WAZUH_HOME}/etc/ossec.conf \
"

COMPATIBLE_HOST = "(aarch64|arm).*-linux"
