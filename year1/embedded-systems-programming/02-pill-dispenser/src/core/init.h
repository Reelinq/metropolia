#pragma once

#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "pico/util/queue.h"
#include "config.h"
#include "motorfunctions.h"
#include "piezofunctions.h"
#include "lorafunctions.h"
#include "hardware/i2c.h"

void init_everything(void);
