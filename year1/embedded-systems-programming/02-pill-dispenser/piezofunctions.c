#include "piezofunctions.h"

static queue_t piezo_events;

void piezo_gpio_callback(uint gpio, uint32_t event_mask) {
    int value = 1;
    queue_try_add(&piezo_events, &value);
}

void piezo_init_queue(void) {
    queue_init(&piezo_events, sizeof(int), QUEUELEN);
}

bool piezo_detected() {
    int num = 0;
    while (queue_try_remove(&piezo_events, &num));
    return num;
}
