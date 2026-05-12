#pragma once

#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "pico/util/queue.h"
#include "config.h"
#include "motorfunctions.h"

extern queue_t events;

void init_everything(void);
