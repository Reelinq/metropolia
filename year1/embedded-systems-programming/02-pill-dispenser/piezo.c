#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/util/queue.h"
#include "hardware/pwm.h"
#include "config.h"

static queue_t piezo_events;

static void gpio_callback(uint gpio, uint32_t event_mask) {
	int value = 1;
	queue_try_add(&piezo_events, &value);
}

void init_piezo() {
	gpio_init(PIEZO_PIN);
	gpio_pull_up(PIEZO_PIN);
	gpio_set_irq_enabled_with_callback(PIEZO_PIN, GPIO_IRQ_EDGE_FALL, true,  &gpio_callback);

	queue_init(&piezo_events, sizeof(int), QUEUELEN);
}

bool check_piezo() {
	int num = 0;
	while (queue_try_remove(&piezo_events, &num));
	return num; 
}

