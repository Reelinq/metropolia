#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include <time.h>
#include "pico/util/queue.h"

static queue_t events;

static void gpio_callback(uint gpio, uint32_t event_mask);

uint run(int step, int steps, bool reverse);

void dispense(uint amount, uint step);

int calibrate(int step);
