#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/pwm.h"
#include <time.h>
#include "pico/util/queue.h"
#include <string.h>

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


void init_motorpins(void) {
    uint motorpinarr[] = {MOTORPIN1, MOTORPIN2, MOTORPIN3, MOTORPIN4};
    for (uint i=0; i<4; i++) {
        gpio_init(motorpinarr[i]);
        gpio_set_dir(motorpinarr[i], GPIO_OUT);
    }
}

void put_motorpins(bool a, bool b, bool c, bool d) {
    gpio_put(MOTORPIN1, a);
    gpio_put(MOTORPIN2, b);
    gpio_put(MOTORPIN3, c);
    gpio_put(MOTORPIN4, d);
}

void init_opto(void) {
    gpio_init(OPTO_PIN);
    gpio_set_dir(OPTO_PIN, GPIO_IN);
    gpio_pull_up(OPTO_PIN);
    gpio_set_irq_enabled_with_callback(OPTO_PIN, GPIO_IRQ_EDGE_FALL, true, &gpio_callback);
    queue_init(&events, sizeof(int), 10);
}


void motorpins_off(void) {
    gpio_put(MOTORPIN1, false);
    gpio_put(MOTORPIN2, false);
    gpio_put(MOTORPIN3, false);
    gpio_put(MOTORPIN4, false);
}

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


uint run(uint step, uint steps, bool reverse) {
    init_motorpins();
    do {
        put_motorpins(states[step][0],states[step][1], states[step][2], states[step][3]);
        if (reverse == false) step++;
        else step--;
        if (step > 8) step = 1;
        else if (step < 1) step = 8;
        steps--;
        sleep_ms(1);
    } while (steps > 0);
    return step;
}


void dispense(uint amount, uint step) {
    uint steps_per_pill = MAX_STEPS/8;
    if (amount > 8 || amount < 0) printf("Error, amount has to be between 1 & 8\n");
    else {
        for (uint i = 0; i<amount; i++) { 
            run(step, steps_per_pill, false); 
            sleep_ms(300000) //30 second pause between pills as specified in the instructions
        }
    }
}
    
    

uint calibrate(void) {
    printf("Running calibration\n");
    init_opto();
    uint value = 0;
    uint step = 1;
    do {
        run(step, 1, false);
        step++;
        if (step > 8) step = 1;
        queue_try_remove(&events, &value);
    } while (value != 1);
    printf("Calibrated position at step %d\n", step);
    return step;
}

