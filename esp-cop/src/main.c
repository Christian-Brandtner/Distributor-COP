#include "driver/gpio.h"
#include "esp_attr.h"

#define PULSE_INPUT_PIN GPIO_NUM_33


static const uint32_t coil_bitmasks[6] = {
    (1 << GPIO_NUM_4),  // Cylinder out 0
    (1 << GPIO_NUM_5),  // Cylinder out 1
    (1 << GPIO_NUM_18), // Cylinder out 2
    (1 << GPIO_NUM_19), // Cylinder out 3
    (1 << GPIO_NUM_21), // Cylinder out 4
    (1 << GPIO_NUM_22)  // Cylinder out 5
};


static volatile int current_cylinder = 0;


static void IRAM_ATTR pulse_isr(void *arg)
{
    // set which pin we're sending the pulse to
    GPIO.out_w1ts  = coil_bitmasks[current_cylinder];
}

// when interrupted, set variable to the current cylinder
static void IRAM_ATTR hall_cyl_0_isr(void *arg) { current_cylinder = 0; }
static void IRAM_ATTR hall_cyl_1_isr(void *arg) { current_cylinder = 1; }
static void IRAM_ATTR hall_cyl_2_isr(void *arg) { current_cylinder = 2; }
static void IRAM_ATTR hall_cyl_3_isr(void *arg) { current_cylinder = 3; }
static void IRAM_ATTR hall_cyl_4_isr(void *arg) { current_cylinder = 4; }
static void IRAM_ATTR hall_cyl_5_isr(void *arg) { current_cylinder = 5; }

void app_main(void)
{

    // set the config for the pulse pin
    gpio_config_t pulse_conf = {
        .intr_type = GPIO_INTR_NEGEDGE,
        .mode = GPIO_MODE_INPUT,
        .pin_bit_mask = (1ULL << PULSE_INPUT_PIN),
        .pull_up_en = GPIO_PULLUP_ENABLE,
    };
    gpio_config(&pulse_conf); // apply the config physically

    // creating a bitmask for the coil outputs
    uint32_t all_coils_mask = 0; // initialize
    for (int i = 0; i < 6; i++)
    {
        all_coils_mask |= coil_bitmasks[i]; // add each coil_out to the existing bitmask
    }   

    gpio_config_t coil_conf = {
        .intr_type = GPIO_INTR_DISABLE,
        .mode = GPIO_MODE_OUTPUT,
        .pin_bit_mask = all_coils_mask,
    };
    gpio_config(&coil_conf);

    GPIO.out_w1tc = all_coils_mask;


    while (1)
    {

    }
}