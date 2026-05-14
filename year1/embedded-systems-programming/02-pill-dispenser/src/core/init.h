#pragma once

#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "pico/util/queue.h"
#include "config.h"
#include "motorfunctions.h"
#include "piezofunctions.h"
#include "lorafunctions.h"


extern queue_t opto_events;

void init_everything(void);
