#include "init.h"

// --- Opto sensor ---

static void init_opto(void) {
    gpio_init(OPTO_PIN);
    gpio_set_dir(OPTO_PIN, GPIO_IN);
    gpio_pull_up(OPTO_PIN);
}

/// --- Piezo sensor ---

static void init_piezo() {
    gpio_init(PIEZO_PIN);
    gpio_pull_up(PIEZO_PIN);
    gpio_set_irq_enabled_with_callback(PIEZO_PIN, GPIO_IRQ_EDGE_FALL, true,  &piezo_gpio_callback);
    piezo_init_queue();
}

// --- Motor pins, LEDs, and switches ---

static void init_motorpins(void) {
    uint motorpinarr[] = {MOTORPIN1, MOTORPIN2, MOTORPIN3, MOTORPIN4};
    for (uint i=0; i<4; i++) {
        gpio_init(motorpinarr[i]);
        gpio_set_dir(motorpinarr[i], GPIO_OUT);
    }
}

static void init_leds(void) {
    gpio_init(PIN_LED0);
    gpio_set_dir(PIN_LED0, GPIO_OUT);
}

static void init_switches(void) {
    uint switchpinarr[] = {PIN_SW0, PIN_SW1};
    for (uint i=0; i<2; i++) {
        gpio_init(switchpinarr[i]);
        gpio_set_dir(switchpinarr[i], GPIO_IN);
        gpio_pull_up(switchpinarr[i]);
    }
}

static void init_i2c(void) {
    i2c_init(I2C_PORT, I2C_FREQ_HZ);
    gpio_set_function(I2C_SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL_PIN, GPIO_FUNC_I2C);
}

static void init_lora() {
    lora_init_msgs();
}

// --- Initialization ---

void init_everything(void) {
    stdio_init_all();
    init_motorpins();
    init_opto();
    init_piezo();
    init_leds();
    init_switches();
    init_i2c();
    sleep_ms(2000);
    init_lora();
}
