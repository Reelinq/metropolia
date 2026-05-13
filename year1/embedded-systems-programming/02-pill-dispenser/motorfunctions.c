#include "motorfunctions.h"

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

static uint16_t last_opto_trigger_width = 0;
static bool at_leading_edge = false;

// --- Low-level motor control ---

static void put_motorpins(uint8_t a, uint8_t b, uint8_t c, uint8_t d) {
    gpio_put(MOTORPIN1, a);
    gpio_put(MOTORPIN2, b);
    gpio_put(MOTORPIN3, c);
    gpio_put(MOTORPIN4, d);
}

static void motor_step(int *step) {
    put_motorpins(
        states[*step][0],
        states[*step][1],
        states[*step][2],
        states[*step][3]
    );

    (*step)++;

    if (*step > 7) {
        *step = 0;
    }

    sleep_ms(1);
}

// --- Opto sensor helpers ---

static bool opto_is_blocked(void) {
    return gpio_get(OPTO_PIN) == 1;
}

static bool opto_is_clear(void) {
    return gpio_get(OPTO_PIN) == 0;
}

static bool move_until_opto_blocked(int *step, uint16_t max_steps) {
    for (uint16_t i = 0; i < max_steps; i++) {
        motor_step(step);

        if (opto_is_blocked()) {
            return true;
        }
    }

    return false;
}

static bool move_until_opto_clear(int *step, uint16_t max_steps) {
    for (uint16_t i = 0; i < max_steps; i++) {
        motor_step(step);

        if (opto_is_clear()) {
            return true;
        }
    }

    return false;
}

static bool move_to_next_blocked_position(int *step, uint16_t max_steps) {
    if (opto_is_clear()) {
        if (!move_until_opto_blocked(step, max_steps)) {
            return false;
        }
    }

    return move_until_opto_clear(step, max_steps);
}

// --- Calibration helpers ---

static void reset_calibration_state(void) {
    at_leading_edge = false;
    last_opto_trigger_width = 0;
}

static bool find_starting_position(int *step) {
    if (!move_to_next_blocked_position(step, MAX_STEPS)) {
        return false;
    }

    at_leading_edge = true;
    return true;
}

static uint16_t calculate_steps_per_rev(uint32_t total_steps) {
    return total_steps / CALIB_ROTATIONS;
}

static uint16_t calculate_slot_steps(uint16_t steps_per_rev) {
    return steps_per_rev / 8;
}

// --- Measurement / alignment ---

static uint16_t measure_one_rotation(int *step) {
    uint16_t count = 0;
    uint16_t opto_trigger_width = 0;

    for (uint16_t i = 0; i < MAX_STEPS / 8; i++) {
        motor_step(step);
        count++;

        if (opto_is_blocked()) {
            opto_trigger_width = count;
            break;
        }
    }

    if (opto_trigger_width == 0) {
        printf("Error: opto did not become clear\n");
        at_leading_edge = false;
        return 0;
    }

    last_opto_trigger_width = opto_trigger_width;

    for (uint16_t i = count; i < MAX_STEPS; i++) {
        motor_step(step);
        count++;

        if (opto_is_clear()) {
            at_leading_edge = true;
            return count;
        }
    }

    printf("Error: opto did not become blocked again\n");
    at_leading_edge = false;
    return 0;
}

static bool align_opto_fork(int *step) {
    if (!at_leading_edge) {
        if (!move_to_next_blocked_position(step, MAX_STEPS)) {
            printf("Error: could not align opto fork\n");
            return false;
        }

        at_leading_edge = true;
    }

    if (last_opto_trigger_width == 0) {
        printf("Error: slot width was not measured\n");
        return false;
    }

    uint16_t half = last_opto_trigger_width / 2;

    for (uint16_t i = 0; i < half; i++) {
        motor_step(step);
    }

    at_leading_edge = false;
    return true;
}

// --- Public functions ---

uint16_t calibrate(void) {
    int step = 0;

    uint16_t measured_steps[CALIB_ROTATIONS];

    reset_calibration_state();

    printf("Calibrating %d times...\n", CALIB_ROTATIONS);

    if (!find_starting_position(&step)) {
        printf("Calibration failed: could not find starting position\n");
        return 0;
    }

    uint32_t total_steps = 0; // Init after finding starting position to avoid counting extra steps on failed attempts

    for (uint16_t i = 0; i < CALIB_ROTATIONS; i++) {
        uint16_t steps = measure_one_rotation(&step);

        if (steps == 0) {
            printf("Calibration failed at rotation %d\n", i + 1);
            return 0;
        }

        measured_steps[i] = steps;
        total_steps += steps;
    }

    uint16_t steps_per_rev = calculate_steps_per_rev(total_steps);

    if (!align_opto_fork(&step)) {
        printf("Calibration failed: could not align\n");
        return 0;
    }

    uint16_t slot_steps = calculate_slot_steps(steps_per_rev);

    // Print afterward to avoid messing with timing of measurements
    for (uint16_t i = 0; i < CALIB_ROTATIONS; i++) {
        printf(
            "Calibrated revolution %d/%d at %d steps\n",
            i + 1,
            CALIB_ROTATIONS,
            measured_steps[i]
        );
    }

    printf(
        "Calibration complete: slot_steps=%d steps_per_rev=%d\n",
        slot_steps,
        steps_per_rev
    );

    return slot_steps;
}

void dispense_pill(uint16_t slot_steps) {
    int step = 0;

    for (uint16_t i = 0; i < slot_steps; i++) {
        motor_step(&step);
    }
}
