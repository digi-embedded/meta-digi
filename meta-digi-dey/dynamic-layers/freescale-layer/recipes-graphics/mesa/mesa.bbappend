# Copyright (C) 2026, Digi International Inc.

# Disable opencl and its related PACKAGECONFIGs to remove the llvm dependency
# and make room in the rootfs/SDK
PACKAGECONFIG:remove:dey = "opencl libclc gallium-llvm"
