# SSD1306 OLED driver, shared by the exercises that use the display.
add_library(ssd1306 STATIC ssd1306.c)

# The exercises include it as "oled_drivers/ssd1306.h", so expose the
# repository root as an include directory to every target that links this.
target_include_directories(ssd1306 PUBLIC ${CMAKE_SOURCE_DIR})

target_link_libraries(ssd1306 PUBLIC pico_stdlib hardware_i2c)
