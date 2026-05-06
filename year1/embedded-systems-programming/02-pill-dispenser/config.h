#include "pico/stdlib.h"

// --- Opto fork ---

#define OPTO_PIN 28

void init_opto(void) {
    gpio_init(OPTO_PIN);
    gpio_set_dir(OPTO_PIN, GPIO_IN);
    gpio_pull_up(OPTO_PIN);
    gpio_set_irq_enabled_with_callback(OPTO_PIN, GPIO_IRQ_EDGE_FALL, true, &gpio_callback);
    queue_init(&events, sizeof(int), 10);
}

// --- Piezo sensor ---

#define PIEZO_PIN 27

void init_piezo(void) {
    gpio_init(PIEZO_PIN);
    gpio_set_dir(PIEZO_PIN, GPIO_IN);
    gpio_pull_up(PIEZO_PIN);
}

// --- Stepper motor controller ---

#define MOTORPIN1 2
#define MOTORPIN2 3
#define MOTORPIN3 6
#define MOTORPIN4 13

void init_motorpins(void) {
    uint motorpinarr[] = {MOTORPIN1, MOTORPIN2, MOTORPIN3, MOTORPIN4};
    for (uint i=0; i<4; i++) {
        gpio_init(motorpinarr[i]);
        gpio_set_dir(motorpinarr[i], GPIO_OUT);
    }
}

// --- LoRaWAN ---

#define UART_TX_PIN 4
#define UART_RX_PIN 5

// --- LEDs ---

#define PIN_LED0 20
#define PIN_LED1 21
#define PIN_LED2 22
