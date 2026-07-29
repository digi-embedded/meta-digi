# Copyright (C) 2026, Digi International Inc.

# Disable opencl and its related PACKAGECONFIGs in the nativesdk version to
# avoid building nativesdk-llvm, which is quite big (110 MiB) and resource
# intensive during builds
PACKAGECONFIG:remove:class-nativesdk:dey = "opencl libclc gallium-llvm"
