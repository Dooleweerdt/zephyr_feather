# CMakeLists.txt

cmake_minimum_required(VERSION 3.20.0)

# Find the Zephyr package and import its build functions
# HINTS tells CMake where to look for Zephyr. Assumes you have set
# the ZEPHYR_BASE environment variable.
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(my_mp_app)

# This is the key step: Add the MicroPython Zephyr port as a subdirectory.
# Its own CMakeLists.txt contains all the logic for building MicroPython.
add_subdirectory(micropython/ports/zephyr)

# Point the build system to your manifest file for freezing modules.
set(FROZEN_MANIFEST ${CMAKE_CURRENT_SOURCE_DIR}/modules/manifest.py)

# Add your application's source files.
# The 'app' target is created by Zephyr's project() call.
target_sources(app PRIVATE src/main.c)
