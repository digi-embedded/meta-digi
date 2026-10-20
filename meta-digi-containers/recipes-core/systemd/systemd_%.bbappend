# Copyright (C) 2026 Digi International Inc.

# Podman and LXC do not require the OpenSSL support enabled for libvirt.
PACKAGECONFIG:remove = " openssl"

# Ignore whitespace left by removed options when computing task signatures.
PACKAGECONFIG[vardepvalue] = "${@' '.join(d.getVar('PACKAGECONFIG').split())}"
