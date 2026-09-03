# Copyright (C) 2026, Digi International Inc.

# CCIMX93 uses TensorFlow Lite with the Ethos-U delegate and has no OpenCL
# implementation. Do not pull an OpenCL ICD runtime for this CPU/NPU-only use.
RDEPENDS_OPENCL:ccimx93 = ""
