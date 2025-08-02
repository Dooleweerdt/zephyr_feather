# modules/manifest.py

# Use module() to freeze a single .py file from the same directory.
# It will be importable as 'import my_utils'.
module("my_utils.py")

# Include modules from the micropython-lib repository
include("$(MPY_DIR)/extmod/asyncio")

# Require standard library modules
require("struct")

# Include Micropython BLE example from git submodule:
module("hid_services.py", base_path="MicroPythonBLEHID")
module("joystick_example.py", base_path="MicroPythonBLEHID/examples/async")

# Include PPM library for handling PPM signals
module("ppm_decoder.py")

# High-level script - to couple stuff together
module("ppm_controller.py")
