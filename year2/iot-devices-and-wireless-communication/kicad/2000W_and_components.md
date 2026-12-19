# Engine heater controller: 2,000 W calculation and parts guide

This describes the 74 × 58 mm board in this folder (`smart-block-heater-controller.kicad_pcb` and `smart-block-heater-controller.kicad_sch`).

The device does three jobs:

1. Switches a DEFA/Calix engine heater over Wi-Fi.
2. Measures the energy it uses.
3. Works out engine temperature from the heater's resistance while the heater is off.

## 1. The 2,000 W calculation

### Current

| Quantity | Formula | Result |
|---|---|---|
| Current at 2,000 W | 2000 W / 230 V | **8.7 A** |
| Heater resistance | 230² / 2000 | **26.45 Ω** |
| Same heater at 253 V (mains +10 %) | 253 / 26.45 | **9.6 A**, about 2,420 W |

The relay, fuse and fuse holder are all 10 A parts. 2,000 W therefore fits, but with little to spare when mains voltage is high. Treat 2,000 W as a hard maximum.

### Heat made on the board at 8.7 A

Heat in a part is current² × resistance.

| Source | Resistance | Heat |
|---|---|---|
| All live and neutral copper | about 20 mΩ | 1.5 W |
| Fuse (estimate, hot) | about 9 mΩ | 0.7 W |
| Relay contacts, good (estimate) | about 2.6 mΩ each | 0.4 W for both |
| Relay contacts, worn (estimate) | about 10 mΩ each | 1.5 W for both |
| Relay coil | 47 Ω at 5 V | 0.53 W |
| Current shunt R7 | 1 mΩ | 0.08 W |

The relay datasheet allows up to 50 mΩ per contact. That would be 3.8 W in each one, which is worse than any case modelled here.

### Resulting temperature

These are calculated rises above the air **inside the case**:

| Case | Hottest spot |
|---|---|
| Copper only | about +37 °C |
| Copper, coil, fuse and good contacts | about +80 °C |
| Copper, coil, fuse and worn contacts | about +125 °C |

**What this means:** the copper is wide enough. The fuse holder and relay pins are the hot spots, and +125 °C is too hot for ordinary circuit board material.

**These numbers are modelled, not measured.** The model assumes 1 oz copper, normal still-air cooling on both sides, and that all fuse and contact heat goes into the board. Before ordering a batch, run one prototype at 2,000 W in the closed case until it stops warming up, and measure those two spots.

## 2. What each part does

Not every part is needed for the device to switch on. Some are there for safety, accuracy or convenience, so the "Type" column says which:

- **Core:** a main function stops without it.
- **Safety:** the device may still run, but a fault could damage it or become dangerous.
- **Accuracy:** it runs, but readings or stability get worse.
- **Extra:** useful, but the device works without it.

### Mains power path

| Part | Role | Without it | Type |
|---|---|---|---|
| J1 | Mains inlet: live, neutral, earth | No power gets in | Core |
| J2 | Outlet to the heater | The heater cannot be connected | Core |
| F1 (10 A slow-blow: fuse SCT520T10A250V, holder Schurter 0031.8201, black cover 0853.0575) | Cuts live power on overload or short circuit | Wires and board could burn in a fault | Safety |
| RV1 | Absorbs mains voltage spikes | Spikes can destroy the power supplies and chips | Safety |
| K1 (HF140FF, 10 A) | Switches live and neutral to the heater. When off, it cuts both outlet pins and the whole measuring side off from mains, then connects the heater to the measuring circuit | No heating control and no engine temperature, and the outlet would stay connected to mains | Core, Safety |
| Q1 | Lets the weak Wi-Fi module signal drive the relay coil | The relay never switches | Core |
| D1 | Absorbs the coil's voltage kick at switch-off | The kick can destroy Q1 | Safety |
| R12 | Holds the relay off while the module starts | The heater could switch on by itself at power-up | Safety |

**Outlet when the heater is off:** K1 opens both the live and the neutral wire. Only R10 + R5 (1.12 MΩ) and the insulation of U3 and U8 remain between mains and the outlet. Simulated current through a person touching an outlet pin is about 0.2 mA, plus up to 0.25 mA leakage from U3, with the wall plug either way round. A relay contact that welds shut can still leave a pin live, so always unplug before servicing.

### Power supplies

| Part | Role | Without it | Type |
|---|---|---|---|
| U4 (YLPTEC LD03-23B05R2) | Isolated 230 V to 5 V supply, rated -40 to +85 °C | No relay and no Wi-Fi | Core |
| U7 | Turns 5 V into 3.3 V for the Wi-Fi side | The Wi-Fi module has no power | Core |
| U3 (YLPTEC LD03-23B03R2) | Isolated 230 V to 3.3 V supply for the measuring side, rated -40 to +85 °C | No energy or temperature measurement | Core |
| F2 (1 A slow-blow, soldered in) | Cuts live power to U3 and U4 if one of them fails | A failed supply could overheat or burn. F1 is too large to protect them | Safety |
| R32 (12 Ω, 3 W, fusible) | Limits the current rush at plug-in and softens mains spikes. Must be the wirewound fusible type | The rush and spikes can damage U3 and U4 or blow F2 | Safety |
| C22, C23 (150 µF) | Steady the 5 V and 3.3 V outputs. The + side must face the right way | More ripple, which can disturb the Wi-Fi and the readings | Accuracy |
| D8, D9 | Clamp the 5 V and 3.3 V rails if a supply puts out too much voltage | A failed supply could destroy the chips it feeds | Safety |
| C11, C12 | Keep U7 stable | The 3.3 V supply can oscillate | Accuracy |
| C13, C15 | Store energy for the relay and Wi-Fi bursts | Voltage dips can reset the module | Accuracy |

U3 and U4 share F2 and R32. At -40 °C each supply can give 80 % of its full power.

### Wi-Fi and control

| Part | Role | Without it | Type |
|---|---|---|---|
| U1 (Ai-WB2-01M) | Wi-Fi and main processor | The device has no brain and no connection | Core |
| U5 | Watchdog: resets U1 if the software freezes | A frozen device could leave the heater on | Safety |
| U8 | Passes data between the Wi-Fi side and the mains side without an electrical connection | No measurements reach U1. A plain wire here would put mains on the Wi-Fi side | Core, Safety |
| R3 | Holds U1 enabled | U1 may not start reliably | Core |
| R4, R13, R14 | Keep the data lines in a known state | Random or corrupted readings, mainly at start-up | Accuracy |
| C14, C16, C17 | Smooth the supply at U1, U5 and U8 | Random resets or data errors | Accuracy |
| LED1, LED2 | Green and red status lights | No visible status | Extra |
| R15, R16 | Limit LED current | The LEDs or U1's pins can be damaged | Safety |
| TP1–TP7 | Pads for programming and testing. TP7 turns the watchdog off while flashing | Loading the first firmware is very difficult | Extra |

### Energy metering

| Part | Role | Without it | Type |
|---|---|---|---|
| U6 (ATM90E26) | Calculates voltage, current, power and energy | No energy metering | Core |
| R7 (1 mΩ) | Sits between the relay and the outlet's neutral pin. Turns heater current into a tiny voltage that U6 can read | The neutral path is open, so there is no heating and no current reading | Core |
| R8, R9, C10 | Filter the current signal | Noisy power readings | Accuracy |
| R10, R5, R6 | Divide 230 V down to about 0.2 V for U6 | No voltage reading. A direct connection would destroy U6 | Core, Safety |
| C9 | Filters the voltage signal | Noisy voltage readings | Accuracy |
| Y1 (SX3B8.192F0810F30), C1, C2 | 8.192 MHz clock for U6 | U6 does not run | Core |
| C3, C4 | Steady U6's internal reference | Energy readings drift | Accuracy |
| C5–C8 | Smooth U6's supply | Noise or resets in U6 | Accuracy |
| R11 (0 Ω) | Ties the measuring side's ground to the outlet side of the relay's neutral contact, at one point | U6 has no reference while heating, and the temperature measuring current has no way back | Core |

### Engine temperature from heater resistance

With the relay off, the outlet is cut off from mains. A small current (about 1.3 mA) then flows through a known 1 kΩ resistor (R1) and the heater. Comparing the two voltages gives the heater's resistance:

`R_heater = 1000 Ω × (voltage across heater / voltage across R1)`

Resistance changes with temperature, so the software turns it into °C:

`T = T0 + (R_heater / R0 − 1) / α`

`R0` is the resistance measured at a known temperature `T0`. `α` depends on the heater's wire, so it must be found by calibration.

This only works well if the heater's resistance changes by more than about 0.5 Ω between cold and warm.

**What the software must do:**

- Set U9 to gain 4 or lower with its built-in amplifier bypassed (`PGA_BYPASS = 1`). The heater signal is too close to 0 V for the amplifier.
- Ignore U6's mains voltage while the heater is off. It can only be read while the heater is on.
- Send no data to U6 or U9 for about 20 ms around each relay switch, then check that U6's settings are still correct.

| Part | Role | Without it | Type |
|---|---|---|---|
| U9 (ADS1220) | 24-bit converter that reads the tiny voltages | No engine temperature | Core |
| R1 (1 kΩ, 0.01 %) | The known resistor everything is compared with. It carries the same current as the heater | Nothing to compare with, so no temperature | Core |
| R17, D2 | Feed the measuring current. D2 also stops fault current flowing back into the supply | No measuring current | Core, Safety |
| R18, R19 (390 Ω) | Limit current if mains reaches the measuring circuit | One relay fault could destroy the measuring side | Safety |
| RT1 | Heats up and chokes off the current if that fault lasts | R18 and R19 could overheat | Safety |
| D3, D7 (BAV199) | Clamp fault voltage on the measuring current path to a safe level | U9, U6 and U8 could be destroyed | Safety |
| R22–R24 (33 kΩ) | Bring the heater voltage, taken after the relay, to U10 while holding back 230 V | No heater voltage reading. A direct connection would destroy U10 and U9 | Core, Safety |
| D6 (BAV199) | Clamps that signal while the heater is on. Its very low leakage keeps the reading true | U10 could be damaged each time the heater runs | Safety |
| R30 | Keeps leftover clamp current out of U10 | Extra stress on U10's input | Safety |
| U10 (TLV333), C25 | Copies the heater voltage for U9 without loading R22–R24. C25 smooths its supply | U9's own input current through R22–R24 could shift the result by roughly 10 °C | Accuracy |
| R34 | Gives U10's output a steady light load | U10 may not read the smallest voltages correctly | Accuracy |
| R31, R33, C20, C24 | Filter the heater signal. R31 senses the heater's neutral end | The temperature reading jumps around | Accuracy |
| R28, R35, C21 | Bring the voltage across R1 to U9 as its reference, filtered and protected | No reference, so no temperature reading, and U9 is exposed to faults | Core, Safety |
| R29 | Drains stray current so the 3.3 V measuring supply cannot creep up | A fault could push the supply too high | Safety |
| C18, C19 | Smooth U9's supply | Noisier temperature reading | Accuracy |

### Second temperature sensor and mounting

| Part | Role | Without it | Type |
|---|---|---|---|
| U2 (DS18B20) | Measures temperature at the board, not at the engine | No check for an overheating case | Extra |
| R2 | Pull-up the DS18B20 needs to send data | U2 cannot be read | Extra |
| H1–H4 | M3 mounting holes. Use plastic screws | The board cannot be fixed safely in the case | Safety |

## 3. Ordering the parts

Every part on the board has its maker's number and LCSC number in the schematic (fields `MPN` and `LCSC Part`). The bare pads TP1–TP7 and holes H1–H4 need none.

F1 is three items: holder, fuse (`Fuse LCSC`) and cover (`Cover LCSC`).

**Out of stock at LCSC on 17 December 2026:**

| Part | Number | What to do |
|---|---|---|
| U3 | LD03-23B03R2, C46594380 | Wait, or use LZTEC LD03-23B03R2 (C53190597) for a prototype and check its output. Never use the LZTEC for U4 |
| R1 | RNCF0805TKT1K00, C4289213 | RT0805BRB071KL (C864177) drifts equally little with temperature (10 ppm/°C). Its 0.1 % tolerance is removed by calibration |
| R18, R19 | CRCW2512390RJNEGHP, C1702859 | Buy from another shop. This type is made to survive pulses, which matters if K1 fails |
| RT1 | B59807A0090A062, C2649931 | Buy from another shop. No substitute checked |
| F1 holder and cover | 0031.8201, C3204125 and 0853.0575, C17671576 | Buy from another shop |

Only about 20 pieces each of U1, U7 and K1 were left, which is enough for a prototype but not for a batch.
