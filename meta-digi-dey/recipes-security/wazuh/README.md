# Wazuh agent recipe

This directory contains a Yocto Project 6.0 (Wrynose) recipe for the Wazuh
agent on Digi ConnectCore platforms.

The recipe cross-compiles and packages the complete Wazuh Unix agent for
AArch64 with the DEY toolchain. The target distribution must use systemd.

Wazuh's official precompiled AArch64 dependencies are declared in
`wazuh-deps-54.inc`. BitBake downloads them during `do_fetch`, verifies each
archive with SHA256, and unpacks them in the locations expected by Wazuh. No
network access is required by the configure or compile tasks. When updating
Wazuh, the dependency include must be updated if `DEPS_VERSION` changes in the
upstream `src/Makefile`; the recipe checks this and fails with an explicit
error if the versions do not match.

The manager address and agent profile can be set from the build configuration:

    WAZUH_MANAGER = "192.0.2.10"
    WAZUH_AGENT_PROFILE = "dey,<machine>"

Add the package to an image from `conf/local.conf`:

    IMAGE_INSTALL:append = " wazuh-agent"

For a maintained product image, add `wazuh-agent` to the image recipe or to a
packagegroup used by that image instead. The recipe installs and enables
`wazuh-agent.service`, creates the `wazuh` system user and group, and places the
agent below `/var/ossec`.

After booting the target, check the service and its component processes with:

    systemctl status wazuh-agent
    /var/ossec/bin/wazuh-control status
    journalctl -u wazuh-agent

The package does not contain enrollment credentials. To enroll the target
manually, run:

    /var/ossec/bin/agent-auth -m MANAGER_ADDRESS
    systemctl restart wazuh-agent
