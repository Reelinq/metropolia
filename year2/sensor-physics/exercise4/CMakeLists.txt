add_executable(exercise4 exercise4.c)

target_link_libraries(exercise4 pico_stdlib hardware_adc hardware_i2c ssd1306)

# Output over USB serial, not UART
pico_enable_stdio_usb(exercise4 1)
pico_enable_stdio_uart(exercise4 0)

# Create map/bin/hex/uf2 files
pico_add_extra_outputs(exercise4)
