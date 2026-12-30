# Sensor Physics

| Folder | What it is | Work |
|---|---|---|
| [`labs/lab1`](labs/lab1) | Identifying components, resistors and voltage dividers | Team |
| [`labs/lab2`](labs/lab2) | Reading a voltage with the Pico and showing it on an OLED display | Team |
| [`labs/lab3`](labs/lab3) | Measuring temperature with a thermistor | Team |
| [`nfc-poster`](nfc-poster) | Poster about NFC and the report behind it | Team |
| [`system-design`](system-design) | Designing and simulating an NTC temperature measurement circuit in LTspice | Solo |

The team was Boris Savushkin, Roni Mathaldi and Arttu Räikkönen.

## Lab programs

- `lab2-1`: read the ADC, print the raw value over USB serial
- `lab2-2`: show the raw value and voltage on the OLED
- `lab2-4`: show value, voltage and max deviation from 1.65 V on the OLED
- `lab3`: show temperature from an analog sensor on the OLED

They run on a Raspberry Pi Pico W and need the [Pico SDK](https://github.com/raspberrypi/pico-sdk) 2.x, CMake ≥ 3.12, `arm-none-eabi-gcc` and Python 3. To build them, run this in the `labs` folder:

```bash
mkdir build && cd build
cmake -DPICO_SDK_PATH=/path/to/pico-sdk ..
cmake --build . -j
```

To build only one, add for example `--target lab3`. The firmware ends up in `build/lab2/` and `build/lab3/` as `.uf2` files.

## Credits

`labs/oled_drivers/` is the MIT-licensed SSD1306 driver by David Schramm. The LM358 model in `system-design/ltspice` is by National Semiconductor.
