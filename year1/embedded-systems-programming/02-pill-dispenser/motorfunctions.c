#include "motorfunctions.h"

static queue_t opto_events;

void opto_gpio_callback(uint gpio, uint32_t event_mask) {
    if (event_mask & GPIO_IRQ_EDGE_FALL) {
        int value = 1;
        queue_try_add(&opto_events, &value);
    } else if (event_mask & GPIO_IRQ_EDGE_RISE) {
        int value = 2;
        queue_try_add(&opto_events, &value);
    }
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

void put_motorpins(uint8_t a, uint8_t b, uint8_t c, uint8_t d) {
    gpio_put(MOTORPIN1, a);
    gpio_put(MOTORPIN2, b);
    gpio_put(MOTORPIN3, c);
    gpio_put(MOTORPIN4, d);
}

int run(int step, int steps, bool reverse) {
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

int dispense_pill(uint amount, int step, int slot_steps, int steps_per_revolution) {
    if (amount > 8 || amount < 0) printf("Error, amount has to be between 1 & 8\n");
    else {
        for (uint i = 0; i<amount; i++) run(step, slot_steps, false);
    }
    return step;
}

int calibrate_revolution(int *step) {
    queue_init(&opto_events, sizeof(int), 10);
    printf("Calibrating a revolution\n");
    uint value = 0;
    int steps = 0;
    do {
        run(*step, 1, false);
        queue_try_remove(&opto_events, &value);
        steps++;
        if (value != 1) {
            (*step)++;
            if (*step > 7) *step = 0;
        }
    } while (value != 1);
    value = 0;
    do {
        run(*step, 1, false);
        queue_try_remove(&opto_events, &value);
        if (value != 1) {
            (*step)++;
            if (*step > 7) *step = 0;
        }
    } while (value != 1);
    value = 0;
    printf("Calibrated revolution at %d steps\n", steps);
    return steps;
}

int calibrate_position(int *step, int steps_per_revolution) {
    printf("Calibrating position\n");
    int value = 0;
    do {
        run(*step, 1, false);
        queue_try_remove(&opto_events, &value);
        if (value != 1) {
            (*step)++;
            if (*step > 7) *step = 0;
        }
    } while (value != 1);
    value = 0;
    int slot_steps = 0;
    do {
        *step = run(*step, 1, false);
        queue_try_remove(&opto_events, &value);
        if (value != 2) {
            (*step)++;
            if (*step > 7) *step = 0;
            slot_steps++;
            printf("slot=%d steps\n", slot_steps);
        }
    } while (value != 2);
    value = 0;
    printf("Positioning\n");
    *step = run(*step, slot_steps/2, true);
    return slot_steps*1.5; // I don't know how, but it just works
}

uint16_t calibrate(int *step, int calib_rotations, int *slot_steps) {
    calibrate_revolution(step);
    int total_steps = 0;
    for (uint i = 0; i<calib_rotations; i++) {
        total_steps = calibrate_revolution(step);
    }
    uint16_t steps_per_rev = total_steps/(calib_rotations);
    *slot_steps = calibrate_position(step, steps_per_rev);
    return steps_per_rev;
}
