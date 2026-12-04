# IoT Temperature Alarm Device (MQTT)

Working Pico W firmware + server. Both device and website show the RP2040 temperature, the low and high thresholds and the alarm status. Telemetry and confirmed thresholds are published to a Mosquitto broker and it accepts threshold requests from the browser dashboard. The alarm rules stay in the `alarm_logic` library.

### Requirements
Pico W on the course add-on board, Pico Debug Probe, CMake, Ninja, Pico SDK (`PICO_SDK_PATH` set), Arm toolchain, OpenOCD, VS Code with Cortex-Debug. Host: Mosquitto and Node.js.

`firmware/libs/pico-libs` is cloned from `https://gitlab.metropolia.fi/josephh/pico-libs.git` with its nested Paho submodule (`git clone --recurse-submodules`). Copy `firmware/src/config.example.hpp` to `config.hpp` and fill in the Wi-Fi name, password and broker IP.

### Build and flash

| Command | What it does |
|---|---|
| `./build.sh` | Builds Release in `build/` |
| `./build.sh flash` | Builds Release and flashes it over SWD with OpenOCD |
| `./build.sh debug` | Builds Debug in `build/` |
| `./build.sh debug flash` | Builds Debug and flashes it |

Debug: build with `./build.sh debug`, then press F5 in VS Code.

### Run the host side
`./start-lab.sh`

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

## Architecture

```
Browser <--HTTP--> Express (server.ts) <--MQTT--> Mosquitto <--Wi-Fi--> Pico W (main.cpp)
        GET /api/state    keeps a copy of device state                  DeviceState + alarm_logic
        PUT /api/alarms   publishes requests                            OLED, LEDs, buttons, encoder
```

| Topic | Direction | QoS | Retained | Payload |
|---|---|---|---|---|
| `iot/pico1/telemetry` | Pico → server | 0 | no | `{"temperatureC":24.3,"alarmStatus":"NORMAL"}` every 3 s |
| `iot/pico1/alarms/set` | server → Pico | 1 | no | `{"lowAlarmC":18,"highAlarmC":28}` |
| `iot/pico1/alarms/reported` | Pico → server | 1 | yes | `{"lowAlarmC":18.0,"highAlarmC":28.0}` |

The Pico accepts `alarms/set` only if it has exactly the two keys, both finite numbers within 0 to 60 and LOW < HIGH. Otherwise it logs `[CMD] rejected` and keeps the old values.


## Test Results

- **Boot and normal operation:** Verified that the Pico obtains a Wi-Fi IP address, connects to MQTT, and shows matching temperature and status information on the OLED and in the browser.
- **Browser threshold changes:** Verified that changing thresholds in the browser publishes an `alarms/set` message, updates the Pico’s local state, and is confirmed through `alarms/reported`.
- **Pico threshold changes:** Verified that changes made using the Pico’s physical inputs update the OLED and LEDs, publish an `alarms/reported` message, and appear in the browser.
- **Invalid command:** Verified that the Pico rejects invalid threshold commands and keeps the previously applied thresholds unchanged.
- **Broker stopped:** Verified that the local interface continues to operate and that the connection failure is logged without freezing the device.
- **Broker restarted:** Verified that after the Pico resets, its MQTT subscription and telemetry resume, and its applied thresholds are reported.
- **Express server restarted:** Verified that the server resumes receiving telemetry and displays the last retained reported thresholds.

## Command traces

Broker log of Pico startup
```
1796381297: New client connected from 172.20.10.12:59289 as course-pico1 (p3, c1, k30).
1796381297: Received SUBSCRIBE from course-pico1
1796381297:     iot/pico1/alarms/set (QoS 1)
1796381297: course-pico1 1 iot/pico1/alarms/set
1796381297: Received PUBLISH from course-pico1 (d0, q1, r1, m1, 'iot/pico1/alarms/reported', ... (36 bytes))
1796381297: Received PUBLISH from course-pico1 (d0, q0, r0, m0, 'iot/pico1/telemetry', ... (44 bytes))
```
Sub log on alarm settings change:
```
2026-12-04T12:51:15+0200 iot/pico1/telemetry [q0 r0] {"temperatureC":21.5,"alarmStatus":"NORMAL"}
2026-12-04T12:51:17+0200 iot/pico1/alarms/set [q0 r0] {"lowAlarmC":11,"highAlarmC":22}
2026-12-04T12:51:17+0200 iot/pico1/alarms/reported [q0 r0] {"lowAlarmC":11.0,"highAlarmC":22.0}
2026-12-04T12:51:18+0200 iot/pico1/telemetry [q0 r0] {"temperatureC":21.5,"alarmStatus":"NORMAL"}
```

## Design Notes

### One firmware state
The global `DeviceState state` is used by the OLED, LEDs, telemetry and reports. The alarm status is always computed from it by `alarm_logic::evaluate()`.

### Browser change to confirmed value
Express publishes `alarms/set`. The Pico validates it with the same `apply_thresholds()` as Button 3, updates its state and publishes `alarms/reported`. The server takes new thresholds only from that message.

### When a local change is reported
Only when Button 3 confirms and the values are accepted. The encoder or a rejected confirm publishes nothing.

### Wi-Fi vs. TCP vs. MQTT
Wi-Fi is the link to the access point, TCP is the connection to the broker (wait for `ESTABLISHED`, not just `ERR_OK`), and MQTT is the session on top (CONNECT `rc=0` and subscribe).

### Reconnect after broker restart
`net_step()` detects the lost connection, drops the client, then reconnects TCP, MQTT and the subscription and republishes the thresholds.

### Local UI vs. network
`net_step()` runs once per loop pass with async Wi-Fi/TCP and timer-based retries. The MQTT callback only sets flags and never draws.

### Retained thresholds, non-retained requests
Reported thresholds are state, so late subscribers should get them. Requests are actions and must not be replayed on reconnect.

### Physical Pico vs. simulator
Both use the same topics, so proof comes from the broker log (client `course-pico1` from the Pico's own IP, simulator stopped), the UART log and physical button/OLED changes.
