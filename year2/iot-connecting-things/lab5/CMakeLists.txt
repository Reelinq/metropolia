cmake_minimum_required(VERSION 3.13)

set(PICO_BOARD pico_w CACHE STRING "Target board")
include($ENV{PICO_SDK_PATH}/external/pico_sdk_import.cmake)

project(iot_device C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

pico_sdk_init()

set(PICO_DISPLAY_SSD1306 ON CACHE BOOL "" FORCE)
set(PICO_DISPLAY_EPD154 OFF CACHE BOOL "" FORCE)
set(PICO_DISPLAY_ST7789 OFF CACHE BOOL "" FORCE)

add_subdirectory(libs/pico-libs/pico-i2c)
add_subdirectory(libs/pico-libs/pico-display)
add_subdirectory(libs/pico-libs/pio_encoder)

add_subdirectory(lib/alarm_logic)

add_executable(iot_device src/main.cpp)

# Avoid optimizations for debugging
target_compile_options(alarm_logic PRIVATE -O0 -g)
target_compile_options(iot_device PRIVATE -O0 -g)

target_link_libraries(iot_device PRIVATE
	pico_stdlib
	pico_i2c
	pico_display
	alarm_logic
	hardware_adc
	hardware_gpio
	pio_encoder
)

pico_enable_stdio_usb(iot_device 0)
pico_enable_stdio_uart(iot_device 1)

# We use the ELF file with the Pico Debug Probe.
