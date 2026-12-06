#ifndef BOARD_H
#define BOARD_H

#include "driver/gpio.h"

// --- SYSTEM INPUTS ---
#define TACH_PULSE_PIN GPIO_NUM_33

#define NUM_CYLINDERS 8

// --- DISTRIBUTOR SYNCHRONIZATION INPUTS ---

static const gpio_num_t SYNC_PINS[NUM_CYLINDERS] = {
    GPIO_NUM_36, // SYNC_IN_1 (External 10k pull-up required)
    GPIO_NUM_39, // SYNC_IN_2 (External 10k pull-up required)
    GPIO_NUM_34, // SYNC_IN_3 (External 10k pull-up required)
    GPIO_NUM_35, // SYNC_IN_4 (External 10k pull-up required)
    GPIO_NUM_25, // SYNC_IN_5
    GPIO_NUM_26, // SYNC_IN_6
    GPIO_NUM_27, // SYNC_IN_7
    GPIO_NUM_32  // SYNC_IN_8
};

// --- IGNITION DRIVER OUTPUTS ---

static const gpio_num_t IGN_DRV_PINS[8] = {
    GPIO_NUM_4,  // IGN_DRV_1
    GPIO_NUM_13, // IGN_DRV_2
    GPIO_NUM_14, // IGN_DRV_3
    GPIO_NUM_16, // IGN_DRV_4
    GPIO_NUM_17, // IGN_DRV_5
    GPIO_NUM_21, // IGN_DRV_6
    GPIO_NUM_22, // IGN_DRV_7
    GPIO_NUM_23  // IGN_DRV_8
};

#endif // BOARD_H