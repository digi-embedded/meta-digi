# Copyright (C) 2026, Digi International Inc.

DEBUG_PREFIX_MAP:remove:class-nativesdk = "-fcanon-prefix-map"
BBCLASSEXTEND = "native nativesdk"

# The top-level Makefile sets CC to gcc, overriding BitBake's environment.
# Pass it on make's command line so each variant uses its configured compiler.
EXTRA_OEMAKE:append = ' CC="${CC}"'

# soc.mak uses BUILD_LDFLAGS, which contains build-host paths in nativesdk
# builds. Use the SDK linker flags when building the nativesdk variant.
EXTRA_OEMAKE:append:class-nativesdk = ' BUILD_LDFLAGS="${LDFLAGS}"'

# The SDK executable must compile and link against the SDK zlib.
DEPENDS:remove:class-nativesdk = "zlib-native"
DEPENDS:append:class-nativesdk = " nativesdk-zlib"
