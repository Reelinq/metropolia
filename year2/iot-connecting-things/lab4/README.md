# IoT Temperature Alarm Firmware

Pico W firmware that evaluates simulated temperatures against low and high alarm thresholds and shows the temperature and alarm status on an SSD1306 OLED. The alarm rules are in a separate hardware-independent library. There is still no Wi-Fi, MQTT or on-chip sensor.

### Requirements
Pico W on the course add-on board with the OLED, Pico Debug Probe, CMake, Ninja, Pico SDK (`PICO_SDK_PATH` set), Arm toolchain, OpenOCD, and VS Code with Cortex-Debug.

The OLED uses I²C1, GP14 SDA, GP15 SCL, 400 kHz and address `0x3C`.

### Build and flash

| Command | What it does |
|---|---|
| `./build.sh` | Builds Release in `build-release/` |
| `./build.sh flash` | Builds Release and flashes it over SWD with OpenOCD |
| `./build.sh debug` | Builds Debug in `build/` |
| `./build.sh debug flash` | Builds Debug and flashes it |

### Debug
Build with `./build.sh debug`, then press F5 in VS Code. Cortex-Debug starts OpenOCD with `build/iot_device.elf` and stops at `main`.

### Debugging observation
With a breakpoint at the `alarm_logic::evaluate()` call, the debugger showed `temperatureC = 15`, `lowThreshold = 15`, `highThreshold = 30` and `status = alarm_logic::Status::Low`, so a reading equal to the low threshold gives LOW. Screenshot: [Variables pane](docs/debug-variables.png).

## Test Results

Tested on the OLED and in the debugger with thresholds 15 and 30.

| Temperature | OLED status |
|---|---|
| 12.0 °C | LOW |
| 15.0 °C | LOW |
| 23.4 °C | NORMAL |
| 30.0 °C | HIGH |
| 32.5 °C | HIGH |

Both boundary values behave as specified. Photos: [LOW](docs/oled-low.png), [NORMAL](docs/oled-normal.png), [HIGH](docs/oled-high.png).


## Design Notes

### Display driver selection
`pico-display` has the options `PICO_DISPLAY_SSD1306`, `PICO_DISPLAY_EPD154` and `PICO_DISPLAY_ST7789`, all ON by default, and its `CMakeLists.txt` adds a driver source file only for each option that is ON. The options must be set before `add_subdirectory()` because the source list is decided while that file is processed, and otherwise the SPI drivers would be built and require `pico_spi`, which is not in this project.

### I²C classes
`PicoI2CBus` owns the I²C controller, its pins and speed, and does the raw transfers to an address. `PicoI2CDevice` binds a bus to one fixed address. `i2c_device` is the abstract interface that `ssd1306` depends on, so the display does not depend on Pico hardware.

### Separate alarm library
`alarm_logic` is a separate CMake target so the alarm rules have their own sources and include directory and no Pico SDK dependency, and can be reused when MQTT is added. The namespace only groups the names `Status`, `evaluate` and `to_string` to avoid collisions, and the CMake target is what compiles the library.

### PUBLIC include directories
`PUBLIC` means the include directory is used both when compiling the library and when compiling every target that links to it, so `iot_device` can include `alarm_logic/alarm_logic.hpp` without its own include path. `PRIVATE` would apply only to the library.

### CMake, Ninja, compiler and linker
CMake reads the `CMakeLists.txt` files and generates `build.ninja`, Ninja runs the build commands and rebuilds only what changed, the compiler turns each `.cpp` into an object file, and the linker combines the objects and libraries into the ELF.

### ELF for debugging
The ELF contains the debug information and symbols that let GDB map addresses to source lines and variable names. A raw binary image has only the bytes, so source-level debugging is not possible with it.

### Changes for real sensor and MQTT
The `temperatures` array would be replaced by an ADC sensor read converted to °C, and the constant thresholds would become variables updated by `alarms/set` messages and reported through `alarms/reported`. The `sleep_ms()` delay would become a non-blocking timer so the MQTT client keeps running.
