#include "init.h"

queue_t events;

static void gpio_callback(uint gpio, uint32_t event_mask) {
    if (event_mask & GPIO_IRQ_EDGE_FALL) {
        int value = 1;
        queue_try_add(&events, &value);
    }
    else if (event_mask & GPIO_IRQ_EDGE_RISE) {
        int value = 2;
        queue_try_add(&events, &value);
    }
}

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

void init_everything(void) {
    stdio_init_all();
    init_motorpins();
    init_opto();
    init_piezo();
    init_leds();
    init_switches();
}
