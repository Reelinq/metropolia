#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdint.h>
#include "pico/stdlib.h"
#include "pico/util/queue.h"
#include "hardware/uart.h"

#define STRLEN 200
#define DATARATE 9600
#define RX 4
#define TX 5
#define BOUNCE 40
#define TRIES 5

#define LONGCH 500000
#define SHORTCH 20000

#define APPKEY "YOUR_APPKEY"

bool lora_msg(char *msg_out);
bool lora_init_msgs(void);
