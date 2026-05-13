#include "pico/stdlib.h"

// Opto fork
#define OPTO_PIN 28

// Piezo sensor
#define PIEZO_PIN 27
#define QUEUELEN 10
// fall time of the item
#define FALLTIME 90

// Stepper motor controller
#define MOTORPIN1 2
#define MOTORPIN2 3
#define MOTORPIN3 6
#define MOTORPIN4 13

/*
// LoRaWAN
#define UART_TX_PIN 4
#define UART_RX_PIN 5
*/

// EEPROM
#define MOTOR_ACTIVE_ADDR 32766 // 2 bytes, expected values are 0x0000 (inactive) and 0xAAAA (active)
#define WHEEL_POS_ADDR 32764 // 2 bytes, expected values are 0-7 for valid positions
#define SLOT_STEPS_ADDR 32760 // 4 bytes, expected value is around 512
#define TRIGGER_STEPS_ADDR 32756 // 4 bytes, expected value is around 315

#define I2C_PORT i2c0
/*#define I2C_SDA_PIN 16
#define I2C_SCL_PIN 17
#define I2C_FREQ_HZ 100000 // 100 kHz standard mode
*/

#define EEPROM_ADDR 0x50 // 1010(fixed) + A1=0 + A0=0 (GND) + 0(fixed) = 0b1010000
#define EEPROM_SIZE 32768u

// LEDs
#define PIN_LED0 20

// Switches
#define PIN_SW0 9
#define PIN_SW1 8

// Configurations
#define SECONDS_BETWEEN_PILLS 30
#define LED_BLINK_INTERVAL_MS 500
#define CALIB_ROTATIONS 3
#define MAX_STEPS 4100 // Safe upper bound (expected value is 4096)
#define EXPECTED_STEPS 4096
#define SLOTS 8
#define EXPECTED_SLOT_STEPS (EXPECTED_STEPS / SLOTS)
