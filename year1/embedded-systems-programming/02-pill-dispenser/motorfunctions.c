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

static bool at_leading_edge = false;

// --- Low-level motor control ---

static void put_motorpins(uint8_t a, uint8_t b, uint8_t c, uint8_t d) {
    gpio_put(MOTORPIN1, a);
    gpio_put(MOTORPIN2, b);
    gpio_put(MOTORPIN3, c);
    gpio_put(MOTORPIN4, d);
}

static void motor_step(int *step, bool backwards) {
    put_motorpins(
        states[*step][0],
        states[*step][1],
        states[*step][2],
        states[*step][3]
    );

    if (backwards) {
        (*step)--;

        if (*step < 0) {
            *step = 7;
        }
    } else {
        (*step)++;

        if (*step > 7) {
            *step = 0;
        }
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

static bool move_until_opto_blocked(int *step, uint16_t max_steps, bool backwards) {
    for (uint16_t i = 0; i < max_steps; i++) {
        motor_step(step, backwards);

        if (opto_is_blocked()) {
            return true;
        }
    }

    return false;
}

static bool move_until_opto_clear(int *step, uint16_t max_steps, bool backwards) {
    for (uint16_t i = 0; i < max_steps; i++) {
        motor_step(step, backwards);

        if (opto_is_clear()) {
            return true;
        }
    }

    return false;
}

static bool move_to_next_blocked_position(int *step, uint16_t max_steps, bool backwards) {
    if (opto_is_clear()) {
        if (!move_until_opto_blocked(step, max_steps, backwards)) {
            return false;
        }
    }

    return move_until_opto_clear(step, max_steps, backwards);
}

// --- Calibration helpers ---

static void reset_calibration_state(void) {
    at_leading_edge = false;
}

static bool find_starting_position(int *step) {
    if (!move_to_next_blocked_position(step, MAX_STEPS, false)) {
        return false;
    }

    at_leading_edge = true;
    return true;
}

static uint16_t calculate_steps_per_rev(uint32_t total_steps) {
    return total_steps / CALIB_ROTATIONS;
}

static uint16_t calculate_slot_steps(uint16_t steps_per_rev) {
    return (steps_per_rev+SLOTS*0.5) / SLOTS;
}

static uint16_t calculate_trigger_steps(uint32_t total_trigger_steps) {
    return total_trigger_steps / CALIB_ROTATIONS;
}

// --- Measurement / alignment ---

static uint16_t measure_one_rotation(int *step, uint16_t *steps_per_trigger) {
    uint16_t count = 0;
    uint16_t trigger_width = 0;

    for (uint16_t i = 0; i < MAX_STEPS / 8; i++) {
        motor_step(step, false);
        count++;

        if (opto_is_blocked()) {
            trigger_width = count;
            break;
        }
    }

    if (trigger_width == 0) {
        printf("Error: opto did not become blocked\n");
        at_leading_edge = false;
        return 0;
    }

    *steps_per_trigger = trigger_width;

    for (uint16_t i = count; i < MAX_STEPS; i++) {
        motor_step(step, false);
        count++;

        if (opto_is_clear()) {
            at_leading_edge = true;
            return count;
        }
    }

    printf("Error: opto did not become clear again\n");
    at_leading_edge = false;
    return 0;
}

static bool align_opto_fork(int *step, uint16_t steps_per_trigger, bool backwards) {
    if (!at_leading_edge) {
        if (!move_to_next_blocked_position(step, MAX_STEPS, backwards)) {
            printf("Error: could not align opto fork\n");
            return false;
        }

        at_leading_edge = true;
    }

    if (steps_per_trigger == 0) {
        printf("Error: trigger width was not measured\n");
        return false;
    }

    uint16_t half = steps_per_trigger / 2;

    for (uint16_t i = 0; i < half; i++) {
        motor_step(step, backwards);
    }

    at_leading_edge = false;
    return true;
}

// --- Public functions ---

calibration_result calibrate(void) {
    calibration_result result = {
        .steps_per_slot = 0,
        .steps_per_trigger = 0,
        .success = false
    };

    int step = 0;

    uint16_t measured_steps[CALIB_ROTATIONS];
    uint16_t measured_triggers[CALIB_ROTATIONS];

    reset_calibration_state();

    printf("Calibrating %d times...\n", CALIB_ROTATIONS);

    if (!find_starting_position(&step)) {
        printf("Calibration failed: could not find starting position\n");
        return result;
    }

    uint32_t total_steps = 0;
    uint32_t total_trigger_steps = 0;

    for (uint16_t i = 0; i < CALIB_ROTATIONS; i++) {
        uint16_t trigger_steps = 0;
        uint16_t rotation_steps = measure_one_rotation(&step, &trigger_steps);

        if (rotation_steps == 0 || trigger_steps == 0) {
            printf("Calibration failed at rotation %d\n", i + 1);
            return result;
        }

        measured_steps[i] = rotation_steps;
        measured_triggers[i] = trigger_steps;

        total_steps += rotation_steps;
        total_trigger_steps += trigger_steps;
    }

    uint16_t steps_per_rev = calculate_steps_per_rev(total_steps);
    uint16_t steps_per_slot = calculate_slot_steps(steps_per_rev);
    uint16_t steps_per_trigger = calculate_trigger_steps(total_trigger_steps);

    if (!align_opto_fork(&step, steps_per_trigger, false)) {
        printf("Calibration failed: could not align\n");
        return result;
    }

    for (uint16_t i = 0; i < CALIB_ROTATIONS; i++) {
        printf(
            "Calibrated revolution %d/%d at %d steps, trigger width %d steps\n",
            i + 1,
            CALIB_ROTATIONS,
            measured_steps[i],
            measured_triggers[i]
        );
    }

    printf(
        "Calibration complete: steps_per_slot=%d steps_per_trigger=%d steps_per_rev=%d\n",
        steps_per_slot,
        steps_per_trigger,
        steps_per_rev
    );

    result.steps_per_slot = steps_per_slot;
    result.steps_per_trigger = steps_per_trigger;
    result.success = true;

    return result;
}

void dispense_pill(uint16_t slot_steps) {
    int step = 0;

    for (uint16_t i = 0; i < slot_steps; i++) {
        motor_step(&step, false);
    }
}

bool recalibrate(wheel_position_state *ws, slot_steps_state *ss, trigger_steps_state *ts) {
    printf("Running safe recalibration\n");

    int step = 0;

    if (ts->value == 0) {
        printf("Recalibration failed: trigger steps is zero\n");
        return false;
    }

    if (!move_to_next_blocked_position(&step, MAX_STEPS, true)) {
        printf("Recalibration failed\n");
        return false;
    }

    at_leading_edge = true;

    if (!align_opto_fork(&step, ts->value, true)) {
        printf("Recalibration alignment failed\n");
        return false;git switch -c advanced --track origin/advanced
    }

    // Move to the last known position based on EEPROM values
    for (uint8_t i = 0; i < ws->value; i++) {
        dispense_pill(ss->value);
    }

    printf("Safe recalibration complete\n");
    return true;
}
