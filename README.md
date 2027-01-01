# Metropolia University of Applied Sciences

My coursework and projects from Metropolia.

## Year 1

| Folder | What it is |
|---|---|
| [`python-flight-game`](year1/python-flight-game) | Flight game in Python and MySQL, group project |
| [`html-css-website`](year1/html-css-website) | Three-page website in HTML and CSS, with a validation and accessibility report |
| [`javascript-exercises`](year1/javascript-exercises) | JavaScript exercises, modules 1–4 |
| [`c-programming-in-iot-devices`](year1/c-programming-in-iot-devices) | C exercises 1–21 and a transcript printer |
| [`embedded-systems-programming`](year1/embedded-systems-programming) | Raspberry Pi Pico labs and the [pill dispenser](year1/embedded-systems-programming/02-pill-dispenser), a group project |

## Year 2

| Folder | What it is |
|---|---|
| [`modern-computer-architecture`](year2/modern-computer-architecture) | Eleven exercises, from ARM assembly on the Pico to caches, pipelines and branch prediction |
| [`object-oriented-programming-in-iot-devices`](year2/object-oriented-programming-in-iot-devices) | C++ labs and the [garage door opener](year2/object-oriented-programming-in-iot-devices/02-garage-door-opener), a group project. The teacher told us to skip lab 10. |
| [`sensor-physics`](year2/sensor-physics) | Three labs with the Pico, an NFC poster and a temperature measurement design in LTspice |
| [`iot-devices-and-wireless-communication`](year2/iot-devices-and-wireless-communication) | [Smart in-line controller for car block heaters](year2/iot-devices-and-wireless-communication/kicad), a group project: KiCad board, report, diagrams, message examples and presentations |
| [`iot-connecting-things`](year2/iot-connecting-things) | Temperature monitor built up over six labs, from a web page to Pico W firmware with MQTT |

## Cloning

The IoT labs use a library that is linked as a submodule. To download everything, clone with:

```bash
git clone --recurse-submodules https://github.com/Reelinq/metropolia.git
```

This repository combines several older ones. Commit dates and authors were kept. The HTML and CSS website, Modern Computer Architecture, IoT Devices and Wireless Communication, and the Sensor Physics reports were added afterwards, with commits dated to around when the work was handed in. Passwords and keys were replaced with placeholders throughout the history.
