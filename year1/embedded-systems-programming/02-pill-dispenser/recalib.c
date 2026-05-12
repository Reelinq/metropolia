int recalib(int step, int slot_steps, uint slots) {
    step = run(step, slot_steps*slots, true);
    int value = 0;
    do {
        step = run(step, 1, true);
        queue_try_remove(&events, &value);
        if (value != 1) {
            step++;
            if (step > 7) step = 0;
        }
    } while (value != 1);
    step = run(step, slot_steps/2, true);
    return step;
}
