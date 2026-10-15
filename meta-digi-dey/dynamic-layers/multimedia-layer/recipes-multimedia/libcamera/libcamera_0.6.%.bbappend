# Copyright (C) 2026, Digi International Inc.

# Qt installs native tools to /usr/libexec, but this is not in PATH
PATH:prepend = "${@bb.utils.contains('DISTRO_FEATURES', 'qt', '${STAGING_LIBEXECDIR_NATIVE}:', '', d)}"
# Add 'gst' packageconfig
PACKAGECONFIG:append:ccimx93 = " gst"
PACKAGECONFIG:append:ccimx8m = " gst"
