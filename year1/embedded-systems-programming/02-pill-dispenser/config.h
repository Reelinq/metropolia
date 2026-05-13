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

/*
// EEPROM
#define MOTOR_ACTIVE_ADDR 32766
#define WHEEL_POS_ADDR 32764
#define CALIB_STEP_ADDR 32762
*/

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
#define SLOTS 8
