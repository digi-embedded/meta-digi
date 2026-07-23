# Copyright (C) 2026, Digi International Inc.

# Disable opencl and its related PACKAGECONFIGs for the ccimx6ul to remove
# the llvm dependency and make room in the rootfs/SDK
PACKAGECONFIG:remove:ccimx6ul:dey = "opencl libclc gallium-llvm"
