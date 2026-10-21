add_executable(exercise1 exercise1.c)

target_link_libraries(exercise1 pico_stdlib hardware_adc)

# Output over USB serial, not UART
pico_enable_stdio_usb(exercise1 1)
pico_enable_stdio_uart(exercise1 0)

# Create map/bin/hex/uf2 files
pico_add_extra_outputs(exercise1)
