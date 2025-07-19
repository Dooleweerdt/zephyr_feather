# modules/manifest.py

# Use module() to freeze a single .py file from the same directory.
# It will be importable as 'import my_utils'.
module("my_utils.py")

# You can also include modules from the micropython-lib repository
# by cloning it and using freeze_tree().
# Example:
# freeze_tree("micropython-lib/micropython/bluetooth/aioble")

# Include Micropython BLE example from git submodule:
module("MicroPythonBLEHID/hid_services.py")
module("MicroPythonBLEHID/examples/async/joystick_example.py")
