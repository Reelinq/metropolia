#include "init.h"

static void init_opto(void) {
    gpio_init(OPTO_PIN);
    gpio_set_dir(OPTO_PIN, GPIO_IN);
    gpio_pull_up(OPTO_PIN);
    gpio_set_irq_enabled_with_callback(OPTO_PIN, GPIO_IRQ_EDGE_FALL, true, &gpio_callback);
    queue_init(&events, sizeof(int), 10);
}

static void init_piezo(void) {
    gpio_init(PIEZO_PIN);
    gpio_set_dir(PIEZO_PIN, GPIO_IN);
    gpio_pull_up(PIEZO_PIN);
}

static void init_motorpins(void) {
    uint motorpinarr[] = {MOTORPIN1, MOTORPIN2, MOTORPIN3, MOTORPIN4};
    for (uint i=0; i<4; i++) {
        gpio_init(motorpinarr[i]);
        gpio_set_dir(motorpinarr[i], GPIO_OUT);
    }
}

void init_everything(void) {
    stdio_init_all();
    init_motorpins();
    init_opto();
    init_piezo();
}
