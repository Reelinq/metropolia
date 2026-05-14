#include "pico/stdlib.h"

// Opto fork
#define OPTO_PIN 28

// Piezo sensor
#define PIEZO_PIN 27
#define QUEUELEN 10
#define FALLTIME 90 // fall time of the item

// Stepper motor controller
#define MOTORPIN1 2
#define MOTORPIN2 3
#define MOTORPIN3 6
#define MOTORPIN4 13

// LoRaWAN
#define STRLEN 200
#define DATARATE 9600
#define UART_RX_PIN 4
#define UART_TX_PIN 5
#define BOUNCE 40
#define TRIES 5

#define LONGCH 500000
#define SHORTCH 20000

#define APPKEY "YOUR_APPKEY"

// EEPROM
#define EEPROM_ADDR 0x50 // 1010(fixed) + A1=0 + A0=0 (GND) + 0(fixed) = 0b1010000
#define EEPROM_SIZE 32768u

#define I2C_PORT i2c0
#define I2C_SDA_PIN 16
#define I2C_SCL_PIN 17
#define I2C_FREQ_HZ 100000 // 100 kHz standard mode

#define MOTOR_ACTIVE_ADDR 32766 // 2 bytes, expected values are 0x0000 (inactive) and 0xAAAA (active)
#define WHEEL_POS_ADDR 32764 // 2 bytes, expected values are 0-7 for valid positions
#define SLOT_STEPS_ADDR 32760 // 4 bytes, expected value is around 512
#define TRIGGER_STEPS_ADDR 32756 // 4 bytes, expected value is around 325
#define DEVICE_STATE_ADDR 32754 // 2 bytes, expected values are 0-2

// LEDs
#define PIN_LED0 20

// Switches
#define PIN_SW0 9
#define PIN_SW1 8

// --- Configuration ---

// Global configuration values - adjust as needed
#define SECONDS_BETWEEN_PILLS 30
#define LED_BLINK_INTERVAL_MS 500
#define CALIB_ROTATIONS 3

// Calibration thresholds - adjust if using a different motor or mechanism
#define MAX_STEPS 4100 // Safe upper bound (expected value is 4096)
#define EXPECTED_STEPS 4096
#define SLOTS 8

// Tolerances for calibration validation
#define EXPECTED_TRIGGER_STEPS 325
#define MIN_TRIGGER_STEPS 320
#define MAX_TRIGGER_STEPS_VALID 330
// Smaller tolerance, as value gets rounded, instead being floored to nearest integer, so should be more consistent
#define EXPECTED_SLOT_STEPS (EXPECTED_STEPS / SLOTS)
#define MAX_SLOT_STEPS 515
#define MIN_SLOT_STEPS 510

// How much states inside main.c
#define DEVICE_STATES_AMOUNT 4
