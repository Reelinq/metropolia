#pragma once

#include "motorfunctions.h"

#define OPTO_PIN 28
#define MOTORPIN1 2
#define MOTORPIN2 3
#define MOTORPIN3 6
#define MOTORPIN4 13
#define MAX_STEPS 4096

static queue_t events;


static void gpio_callback(uint gpio, uint32_t event_mask) {
    int value = 1;
    queue_try_add(&events, &value);
}


static int slot = MAX_STEPS/8;


const static uint8_t states[8][4] = {
    {1, 0, 0, 0},
    {1, 1, 0, 0},
    {0, 1, 0, 0},
    {0, 1, 1, 0},
    {0, 0, 1, 0},
    {0, 0, 1, 1},
    {0, 0, 0, 1},
    {1, 0, 0, 1}
};


int run(int step, int steps, bool reverse) {
    init_motorpins();
    do {
        put_motorpins(states[step][0],states[step][1], states[step][2], states[step][3]);
        steps--;
        if (reverse == false && steps > 0) step++;
        else if (reverse == true && steps > 0) step--;
        if (step > 7) step = 0;
        else if (step < 0) step = 7; 
        sleep_ms(1);
    } while (steps > 0);
    return step;
}


void dispense(uint amount, int step) {
    if (amount > 8 || amount < 0) printf("Error, amount has to be between 1 & 8\n");
    else {
        for (uint i = 0; i<amount; i++) { 
            run(step, slot, false); 
            sleep_ms(300000) //30 second pause between pills as specified in the instructions
        }
    }
}
    
int calibrate(int step) {  
    do {
        run(step, 1, false);
        queue_try_remove(&events, &value);
        if (value != 1) {
            (*step)++;
            if (*step > 7) *step = 0;
        }
    } while (value != 1);
    value = 0;
    do {
        run(step, 1, false);
        queue_try_remove(&events, &value);
        if (value != 2) {
            (step)++;
            if (step > 7) step = 0;
        }
    } while (value != 2);
    run(step, slot/2, true); //lowkey a magic number but the previous method almost always leaves about half a slots worth of slop
return step;


