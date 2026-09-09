# Wazuh agent recipe

This directory contains a Yocto Project 6.0 (Wrynose) recipe for the Wazuh
agent on Digi ConnectCore platforms.

The recipe cross-compiles and packages the complete Wazuh Unix agent for
32-bit and 64-bit Arm platforms with the DEY toolchain. Both systemd and SysV
init are supported.

Wazuh's official precompiled `arm32` and `aarch64` dependencies are declared in
`wazuh-deps-54.inc`. BitBake downloads them during `do_fetch`, verifies each
archive with SHA256, and unpacks them in the locations expected by Wazuh. No
network access is required by the configure or compile tasks. When updating
Wazuh, the dependency include must be updated if `DEPS_VERSION` changes in the
upstream `src/Makefile`; the recipe checks this and fails with an explicit
error if the versions do not match.

The official `arm32` bundle still references legacy glibc time32 symbols.
Those code paths remain subject to the 2038 limitation even though Wazuh code
compiled by the recipe uses DEY's time64 flags. The recipe carries a scoped
`32bit-time` QA exception for 32-bit Arm for this upstream binary constraint.

The manager address and agent profile can be set from the build configuration:

    WAZUH_MANAGER = "192.0.2.10"
    WAZUH_AGENT_PROFILE = "dey,<machine>"

Add the package to an image from `conf/local.conf`:

    IMAGE_INSTALL:append = " wazuh-agent"

For a maintained product image, add `wazuh-agent` to the image recipe or to a
packagegroup used by that image instead. The recipe installs the appropriate
systemd or SysV init integration, creates the `wazuh` system user and group,
and places the agent below `/var/ossec`.

After booting the target, check the service and its component processes with:

    systemctl status wazuh-agent        # systemd
    /etc/init.d/wazuh-agent status      # SysV init
    /var/ossec/bin/wazuh-control status
    journalctl -u wazuh-agent           # systemd

The package does not contain enrollment credentials. To enroll the target
manually, run:

    /var/ossec/bin/agent-auth -m MANAGER_ADDRESS
    systemctl restart wazuh-agent       # systemd
    /etc/init.d/wazuh-agent restart     # SysV init
