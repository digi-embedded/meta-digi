# Copyright (C) 2026, Digi International Inc.

# CC95 demos use the TensorFlow Lite filter, not remote queries, serialized
# tensors, custom Python filters, or an external Ara-2 accelerator. Python
# applications using GStreamer introspection do not need the Python filter.
PACKAGECONFIG:remove:ccimx95 = "ara2 protobuf python3 query"
