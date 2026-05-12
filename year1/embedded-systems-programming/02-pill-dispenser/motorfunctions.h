#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include <time.h>
#include "pico/util/queue.h"
#include "init.h"


int run(int step, int steps, bool reverse);

int dispense_pill(uint amount, int step, int slot_steps, int steps_per_revolution); 

int calibrate_revolution(int *step);

int calibrate_position(int *step, int steps_per_revolution);

int calibrate(int *step, int calib_rotations, int *slot_steps);
