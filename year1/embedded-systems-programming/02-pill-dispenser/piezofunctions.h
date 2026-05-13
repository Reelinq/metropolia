#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/util/queue.h"
#include "hardware/pwm.h"
#include "config.h"

void piezo_gpio_callback(uint gpio, uint32_t event_mask);
void piezo_init_queue(void);
int piezo_detected(void);
