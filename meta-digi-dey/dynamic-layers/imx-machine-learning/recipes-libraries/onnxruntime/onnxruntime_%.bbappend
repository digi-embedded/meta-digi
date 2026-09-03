# Copyright (C) 2026, Digi International Inc.

# NXP's recipe configures pybind11 as a Git safe directory. Keep that
# per-recipe configuration in the task work area, not in the user's home.
export GIT_CONFIG_GLOBAL = "${T}/gitconfig"
