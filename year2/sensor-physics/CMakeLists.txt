cmake_minimum_required(VERSION 3.12)

# Include build functions from Pico SDK
# (pass the SDK location with: -DPICO_SDK_PATH=/path/to/pico-sdk)
include(${PICO_SDK_PATH}/external/pico_sdk_import.cmake)

# We are building for Pico W
set(PICO_BOARD pico_w)

project(pico_exercises C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

# Initialise the Pico SDK (once, for every exercise below)
pico_sdk_init()

add_compile_options(-Wall
        -Wno-format          # int != int32_t as far as the compiler is concerned because gcc has int32_t as long int
        -Wno-unused-function # we have some for the docs that aren't called
        -Wno-maybe-uninitialized
)

# Shared code
add_subdirectory(oled_drivers)

# Exercises (each folder builds its own firmware)
add_subdirectory(exercise1)
add_subdirectory(exercise2)
add_subdirectory(exercise3)
add_subdirectory(exercise4)
