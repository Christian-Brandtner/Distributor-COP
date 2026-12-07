#include "driver/gpio.h"
#include "esp_attr.h"
#include <soc/gpio_struct.h>
#include <board.h>
#include <unistd.h>

#define TACH_PULSE_PIN GPIO_NUM_33

static uint32_t coil_bitmasks[8];
static uint32_t all_coils_mask = 0;


static uint64_t sync_bitmasks[8];
static uint64_t all_syncs_mask = 0;

static volatile int current_cylinder = 0;
// static volatile bool tach_triggered = false;

// Checks which register the pin is in. Allows for modularity such as when a pin change is needed.
static inline bool read_pin_state(gpio_num_t pin)
{
    if (pin < 32)
    {
        return (GPIO.in & (1UL << pin)) != 0;
    }
    else
    {
        return (GPIO.in1.data & (1UL << (pin - 32))) != 0;
    }
}

// static void IRAM_ATTR pulse_isr(void *arg)
// {
//     if (read_pin_state(TACH_PULSE_PIN))
//     {
//         GPIO.out_w1tc = coil_bitmasks[current_cylinder]; // rising edge
//     }
//     else
//     {
//         GPIO.out_w1ts = coil_bitmasks[current_cylinder]; // falling edge
//     }
// }
static void IRAM_ATTR pulse_isr(void *arg)
{
    if (read_pin_state(TACH_PULSE_PIN))
    {
        GPIO.out_w1tc = coil_bitmasks[current_cylinder]; // rising edge (let go)
    }
    else
    {
        GPIO.out_w1ts = coil_bitmasks[current_cylinder]; // falling edge (tapped to ground)
        // tach_triggered = true;                           // Safely flag the main loop
    }
}

static void IRAM_ATTR sync_isr(void *arg)
{
    int cyl_index = (int)arg;
    gpio_num_t pin = SYNC_PINS[cyl_index];

    if (read_pin_state(pin))
    {
        current_cylinder = cyl_index;
    }
    else
    {
       // eventually add predictive cycling 
    }
}

void app_main(void)
{
    // set the config for the pulse pin
    gpio_config_t pulse_conf = {
        .intr_type = GPIO_INTR_ANYEDGE,
        .mode = GPIO_MODE_INPUT,
        .pin_bit_mask = (1ULL << TACH_PULSE_PIN),
        .pull_up_en = GPIO_PULLUP_ENABLE,
    };
    gpio_config(&pulse_conf); // apply the config physically

    for (int i = 0; i < NUM_CYLINDERS; i++)
    {
        coil_bitmasks[i] = (1U << IGN_DRV_PINS[i]);
        all_coils_mask |= coil_bitmasks[i]; // add each coil_out to the existing bitmask

        sync_bitmasks[i] = (1ULL << SYNC_PINS[i]);
        all_syncs_mask |= sync_bitmasks[i];
    }

    gpio_config_t coil_conf = {
        .intr_type = GPIO_INTR_DISABLE,
        .mode = GPIO_MODE_OUTPUT,
        .pin_bit_mask = all_coils_mask,
    };
    gpio_config(&coil_conf);

    gpio_config_t sync_conf = {
        .intr_type = GPIO_INTR_ANYEDGE,
        .mode = GPIO_MODE_INPUT,
        .pin_bit_mask = all_syncs_mask,
        .pull_up_en = GPIO_PULLUP_DISABLE};
    gpio_config(&sync_conf);

    GPIO.out_w1tc = all_coils_mask;

    gpio_install_isr_service(0);

    gpio_isr_handler_add(TACH_PULSE_PIN, pulse_isr, NULL);
    for (int i = 0; i < NUM_CYLINDERS; i++)
    {
        gpio_isr_handler_add(SYNC_PINS[i], sync_isr, (void *)i);
    }

    // while (1)
    // {
    //     
    // }

    while (1)
    {
        // if (tach_triggered)
        // {
        //     tach_triggered = false; // Reset the flag
        //     printf("Tach grounded! Current firing cylinder: %d\n", current_cylinder);
        // }
        usleep(10000); // Yield briefly so FreeRTOS stays happy
    }
}