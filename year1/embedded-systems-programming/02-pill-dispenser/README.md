# Automated Pill Dispenser

An automatic pill dispensor powered by Raspberry Pi Pico with EEPROM for state persistence, using a rotating wheel system. The device will dispense pills once in configurated time, verify the pill dispensation using piezo sensor, and communicate status through LoRaWAN.

---

## Features

- **Power-loss recovery**: The device saves its progress after every step and resumes correctly from wherever it left off on reboot
- **Multi-rotation calibration**: Calibration measurements are taken over several full rotations and averaged, improving accuracy and consistency
- **Slot position tracking**: The current slot is remembered across power cycles, so the dispense sequence is never lost
- **Reliable pill detection**: Pill drops are detected and logged the moment they happen, so a dispensed pill is never silently missed
- **LoRaWAN status reporting**: Boot, calibration, and per-slot dispense results are all reported over the network, with automatic retries if the initial connection fails
- **Single-file configuration**: All timing, tolerances, and credentials live in `config.h`, making the program easy to tweak

---

## Setup and Flashing

### 1. Hardware that you need

| Item | Quantity |
|---|---|
| Raspberry Pi Pico + JWH Add-on Board v1.4 | 1 |
| Raspberry Pi Debug Probe | 1 |
| Grove - LoRa-E5 (STM32WLE5JC) | 1 |
| 28BYJ-48 5V DC Stepper Motor | 1 |
| ULN2003 Stepper Motor Driver Board | 1 |
| Crowtal I2C EEPROM v2.0 | 1 |
| Piezo and Opto-fork sensor (Grove 4-pin compatible) | 1 |
| Motor housing (3D printed) | 1 |
| Dispenser wheel (3D printed) | 1 |
| USB Type-A to Micro USB cable | 2 |
| Grove 4-pin buckled cable | 3 |
| 3-pin JST to 3-pin JST cable | 1 |
| 3-pin JST to 0.1-inch header male cable | 1 |

> **Note:** Many cables may be included with the components (e.g. the LoRa-E5 may come with a Grove cable). Check what's included before buying extra cables.

> **Note:** If you are 3D printing the motor housing yourself, make sure to include a slot for the piezo sensor so that dispensed pills will hit it on the way down. No 3D model is currently available.


> **Note:** If you are a Metropolia student, hardware listed above can be borrowed from the [Metropolia library](https://metropolia.finna.fi/Record/3amk.306337?sid=5349877002).


### 2. Wiring

Connect the components to the Raspberry Pi Pico Add-On Board as follows.

**PicoProbe**
1. Connect the JST-JST cable to the connector marked **D** on the PicoProbe and the other end to the debug connector next to the WiFi module.
2. Connect the JST-Male cable to the connector marked **U** on the PicoProbe and connect the loose ends: orange to GP1, yellow to GP0, and black to GND.
3. Connect a USB-A to Micro USB cable to the PicoProbe and plug the other end into your PC.

**LoRa module**
- Connect the LoRa module to the UART1 connector using a Grove cable.

**Stepper motor**
1. Connect the motor to the driver board using the 5-pin cable.
2. Connect the driver board's VDD, IN1–IN4, and GND pins to connector J13 on the Add-On Board.

**EEPROM**
- Connect the EEPROM to the I2C_0 connector using a Grove cable.

**Piezo and opto-fork sensor**
- Connect both sensors to the ADC_1 connector using a Grove cable.

**Power**
- Connect the Add-On Board to your PC using the second USB-A to Micro USB cable.

### 3. Prerequisites (Linux)

Install the required tools:

```bash
sudo apt install cmake ninja-build gcc-arm-none-eabi openocd
```

Clone the Pico SDK and set the environment variable:

```bash
git clone https://github.com/raspberrypi/pico-sdk.git --recurse-submodules
export PICO_SDK_PATH=/path/to/pico-sdk
```

Add the export to your `~/.bashrc` to make it permanent:

```bash
echo 'export PICO_SDK_PATH=/path/to/pico-sdk' >> ~/.bashrc
source ~/.bashrc
```

### 4. Configure

Open `src/config.h` and set your LoRaWAN AppKey:

```c
#define APPKEY "your_app_key_here"
```

Adjust any other settings such as `SECONDS_BETWEEN_PILLS` or `CALIB_ROTATIONS` if needed. See the [Configuration](#configuration) section for a full explanation.

### 5. Build and Flash (Linux)

Run the build and flash script from the project root:

```bash
chmod +x buildandprogramscript.sh
./buildandprogramscript.sh
```

This will build the project and flash it to the development board via the PicoProbe. The board will reset and start running automatically once flashing is complete.

---

## How does device work

### Configuration

All user-facing settings are in `config.h`:

```c
#define APPKEY "..."               // LoRaWAN AppKey — replace with your own
#define SECONDS_BETWEEN_PILLS 30   // Delay between dispensing pills (seconds)
#define LED_BLINK_INTERVAL_MS 500  // LED blink rate when waiting for input (ms)
#define CALIB_ROTATIONS 3          // Number of full rotations used for calibration
```

Motor/mechanism settings (change if using different hardware):

```c
#define SLOTS 8                    // Number of pill slots in the wheel
#define MAX_STEPS 4100             // Maximum steps per revolution (safety limit)
#define EXPECTED_STEPS 4096        // Expected steps per revolution
```

Calibration tolerances can also be adjusted via `MIN/MAX_SLOT_STEPS` and `MIN/MAX_TRIGGER_STEPS`.

Other settings in `config.h` are intended for developers and should only be changed if you know what you are doing.

### Device States

The device operates as a state machine. The state is persisted to EEPROM so it survives power loss.

```
WAITING_TO_CALIBRATE
        │  (press SW0)
        ▼
   CALIBRATING
        │  (success)
        ▼
WAITING_TO_DISPENSE
        │  (press SW1)
        ▼
DISPENSING_ROTATING  ──────────────────────────────────┐
        │  (slot reached)                               │
        ▼                                               │
DISPENSING_PIEZO_CHECK                                  │
        │  (pill detected or not — LoRa message sent)   │
        ▼                                               │
DISPENSING_WAITING                                      │
        │  (slots < 8)                   │
        └──────────────────────────────────────────────┘
        │  (all 8 slots done)
        ▼
WAITING_TO_CALIBRATE  (wheel reset, ready for refill)
```

### EEPROM Layout

State is stored with bitwise complement redundancy (`value` + `~value`) to detect corruption.

| Address | Size | Contents |
|---|---|---|
| `0x7FF4` (32756) | 4 bytes | Trigger steps (value + ~value) |
| `0x7FF8` (32760) | 4 bytes | Slot steps (value + ~value) |
| `0x7FFC` (32764) | 2 bytes | Device state (value + ~value) |
| `0x7FFE` (32766) | 2 bytes | Wheel position 0–7 (value + ~value) |

If any stored value fails its integrity check, the device will fallback into `WAITING_TO_CALIBRATE` state.

### Power Loss Recovery

The device handles unexpected power loss based on the state stored in EEPROM:

| State at power loss | Recovery behaviour |
|---|---|
| `CALIBRATING` | Automatically re-runs calibration |
| `DISPENSING_ROTATING` | Re-homes the wheel and resumes from the last known position |
| `DISPENSING_PIEZO_CHECK` | Re-runs the pill detection check and resumes from the last known position |
| `DISPENSING_WAITING` | Resumes the waiting timer and resumes from the last known position |

Any other state resumes normally on reboot.

### Calibration

Calibration is triggered by pressing **SW0** while in `WAITING_TO_CALIBRATE` state.

The process:
1. Finds the opto-fork edge as a reference position.
2. Measures the number of steps per full revolution over `CALIB_ROTATIONS` rotations, averaging for accuracy.
3. Measures the opto-fork trigger width (how many steps the fork is clear per pass).
4. Calculates slot and trigger steps from the averaged measurements.
5. Centers the wheel on the first slot (aligns to the midpoint of the trigger).
6. Saves calibration data to EEPROM.

Valid calibration ranges (can be changed in `config.h`):

| Value | Min | Max |
|---|---|---|
| Steps per slot | 510 | 515 |
| Steps per trigger | 250 | 350 |

### Dispensing

Dispensing is triggered by pressing **SW1** while in `WAITING_TO_DISPENSE` state.

For each of the 8 slots:
1. The motor rotates exactly `steps_per_slot` steps to the next slot.
2. The wheel position is saved to EEPROM.
3. After `FALLTIME` (90 ms), the piezo queue is checked for an impact event.
4. A LoRa message is sent reporting success or failure for that slot.
5. If the pill was not detected, the LED blinks 5 times as an alert.
6. The device waits `SECONDS_BETWEEN_PILLS` before moving to the next slot.

After all 8 slots are dispensed, the wheel position resets to 0 and the device returns to `WAITING_TO_CALIBRATE`.

### LoRaWAN

The device uses a long range communication module (LoRa) for sending the devices state into the cloud. The device sends a message for booting the device, calibration being done, for each pill being dispensed and for the device being empty. The device can have only one percent (1%) airtime. This means the device can send one message around every 20 seconds. Fortunately there is enough time between the state changes for this to not be a problem.

The initialisation starts with the device checking the connection with the “AT” command.  The device sends a series of commands to have the correct settings and then sends LoRa its appkey that is needed for connection with the cloud. Lastly the device sends a “JOIN” command and waits for successful joining. In the case of failure the device tries again. Before sending a message, the device checks the connection with the “AT” command. The device then sends the desired message. The device also needs to sleep for a while after a sudden power loss, as otherwise LoRa is unable to reconnect to the server.

The messages are able to be seen by joining the servers Wi-Fi and subscribing to the devices MQTT broker.
