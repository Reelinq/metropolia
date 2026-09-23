# Each program is built into its own firmware
foreach(name lab2-1 lab2-2 lab2-4)
    add_executable(${name} ${name}.c)
    target_link_libraries(${name} pico_stdlib hardware_adc hardware_i2c ssd1306)

    # Output over USB serial, not UART
    pico_enable_stdio_usb(${name} 1)
    pico_enable_stdio_uart(${name} 0)

    # Create map/bin/hex/uf2 files
    pico_add_extra_outputs(${name})
endforeach()
