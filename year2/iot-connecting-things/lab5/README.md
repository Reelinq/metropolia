# IoT Temperature Alarm Device

Pico W firmware that reads the RP2040 on-chip temperature sensor and shows the approximate temperature, the low and high alarm thresholds and the alarm status on an SSD1306 OLED. The thresholds are edited with a rotary encoder and three buttons, and three LEDs show the alarm state. The alarm rules are in the separate hardware-independent `alarm_logic` library from Exercise 4.

### Requirements
Pico W on the course add-on board with the OLED, encoder, buttons and LEDs, Pico Debug Probe, CMake, Ninja, Pico SDK (`PICO_SDK_PATH` set), Arm toolchain, OpenOCD, and VS Code with Cortex-Debug.

`libs/pico-libs` is cloned from `https://gitlab.metropolia.fi/josephh/pico-libs.git`.

### Build and flash

| Command | What it does |
|---|---|
| `./build.sh` | Builds Release in `build/` |
| `./build.sh flash` | Builds Release and flashes it over SWD with OpenOCD |
| `./build.sh debug` | Builds Debug in `build/` |
| `./build.sh debug flash` | Builds Debug and flashes it |

### Debug
Build with `./build.sh debug`, then press F5 in VS Code. Cortex-Debug starts OpenOCD with `build/iot_device.elf` and stops at `main`.

### Board pin mapping

| Function | Schematic net | GPIO |
|---|---|---|
| OLED SDA (I²C1) | `LCD_SDA` | GP14 |
| OLED SCL (I²C1) | `LCD_SCL` | GP15 |
| Encoder phase A | `Rot_A` | GP10 |
| Encoder phase B | `Rot_B` | GP11 |
| Button 1 | `SW_0` | GP9 |
| Button 2 | `SW_1` | GP8 |
| Button 3 | `SW_2` | GP7 |
| LOW LED | `LED0` | GP22 |
| NORMAL LED | `LED1` | GP21 |
| HIGH LED | `LED2` | GP20 |

### User controls

| Control | Action |
|---|---|
| Encoder | Changes the draft value of the selected threshold by 0.5 °C per step |
| Button 1 | Selects the LOW threshold for editing |
| Button 2 | Selects the HIGH threshold for editing |
| Button 3 | Confirms and commits the draft value |

The OLED shows `Temp`, `Low`, `High`, `Draft`, the alarm status and a message line. A `>` marks the selected field. Thresholds can be set from 0.0 to 60.0 °C. A rejected attempt shows `Range 0..60 C` or `Need LOW < HIGH` on the message line.

Photo of the running system: [Running system](docs/running-system.jpg)

## Test Results

Tested on the OLED and the LEDs on the add-on board.

- OLED shows live approximate temperature and threshold
- Encoder movement adjusts the draft threshold in both directions
- Buttons select and confirm values without repeated bounce actions
- Invalid low/high combinations are rejected
- LEDs show LOW/NORMAL/HIGH consistently with the alarm logic
- Local interface works without Wi-Fi or MQTT

Everything works as expected.

## Design Notes

### Die vs. ambient temperature
The RP2040 measures its silicon die, not the surrounding air. The die warms with board activity, so readings may differ from room temperature by several degrees. Supply noise can also shift the reading.

### PIO buffer vs. polling
A PIO state machine records encoder steps in a ring buffer, letting the main loop process them later. This helps prevent fast turns from being missed while the loop is busy, such as during an OLED update.

### Draft vs. confirmed thresholds
Edits stay in a draft until confirmed. That keeps unfinished or invalid changes from affecting alarms and LEDs. If a change is rejected, the confirmed threshold remains unchanged.

### Sensor reading vs. alarm decision
A reading is the measured sensor value. The alarm decision comes from comparing it with the thresholds. So the same reading can lead to a different decision if the thresholds change.

### UI without MQTT
The local interface should keep working when Wi‑Fi or the broker is unavailable. MQTT can be added later for remote control and reporting, without making core functions depend on the network.
