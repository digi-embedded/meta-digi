# Copyright (C) 2026, Digi International Inc.

# Even if we don't install gtk+3-demo in our ccimx6ul images or SDKs, this
# runtime dependency will force a librsvg build, which in turn depends on
# rust-native. Remove the dependency to reduce build overhead.
RDEPENDS:${PN}-demo:remove:dey = "librsvg-gtk"
