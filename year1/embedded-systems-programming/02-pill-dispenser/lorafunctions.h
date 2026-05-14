#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdint.h>
#include "pico/stdlib.h"
#include "pico/util/queue.h"
#include "hardware/uart.h"
#include "config.h"

bool lora_msg(char *msg_out);
bool lora_init_msgs(void);
