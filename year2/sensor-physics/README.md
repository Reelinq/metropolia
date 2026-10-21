# Pico ADC + OLED exercises

Four Raspberry Pi Pico W (RP2040) programs built with the [Pico SDK](https://github.com/raspberrypi/pico-sdk).

1. `exercise1`: read the ADC, print the raw value over USB serial
2. `exercise2`: show the raw value and voltage on the OLED
3. `exercise3`: show value, voltage and max deviation from 1.65 V on the OLED
4. `exercise4`: show temperature from an analog sensor on the OLED

## Build

Requires the Pico SDK 2.x, CMake ≥ 3.12, `arm-none-eabi-gcc` and Python 3.

Configure once (from the repository root):

```bash
mkdir build && cd build
cmake -DPICO_SDK_PATH=/path/to/pico-sdk ..
```

**All exercises together:**

```bash
cmake --build . -j
```

**One specific exercise** (replace `exercise3` with the one you need):

```bash
cmake --build . --target exercise3
```

Firmware images are written to `build/exerciseN/exerciseN.uf2`.

## Credits

`oled_drivers/` is the MIT-licensed SSD1306 driver by David Schramm.
