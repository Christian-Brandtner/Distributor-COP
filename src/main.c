#include "driver/gpio.h"
#include "esp_attr.h"
#include <soc/gpio_struct.h>
#include <board.h>
#include <unistd.h>

#define TACH_PULSE_PIN GPIO_NUM_33

static uint32_t coil_bitmasks[8];
static uint32_t all_coils_mask = 0;

static uint32_t sync_bitmasks[8];
static uint32_t all_syncs_mask = 0;

static volatile int current_cylinder = 0;

static void IRAM_ATTR pulse_isr(void *arg)
{
    if (GPIO.in1.data & (1UL << (TACH_PULSE_PIN - 32))) // high pins = 2nd register. pin 33 out of range for 32 bits
    {
        GPIO.out_w1tc = coil_bitmasks[current_cylinder]; // rising edge
    }
    else
    {
        GPIO.out_w1ts = coil_bitmasks[current_cylinder]; // falling edge
    }
}
static void IRAM_ATTR sync_isr(void *arg)
{
    int cyl_index = (int)arg;
    int pin = SYNC_PINS[cyl_index];

    // convert both banks into a single boolean to use
    bool pin_state = false;
    if (pin < 32)
    {
        pin_state = (GPIO.in & (1UL << pin)) != 0; // check if bank 1 pins are HIGH
    }
    else
    {
        pin_state = (GPIO.in1.data & (1UL << (pin - 32))) != 0; // check if bank 2 pins are HIGH 
    }


    if (pin_state)
    {
        current_cylinder = cyl_index;
    }
    else
    {
        current_cylinder = (cyl_index + 1) % NUM_CYLINDERS;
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
        coil_bitmasks[i] = (1 << IGN_DRV_PINS[i]);
        all_coils_mask |= coil_bitmasks[i]; // add each coil_out to the existing bitmask

        sync_bitmasks[i] = (1 << SYNC_PINS[i]);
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

    while (1)
    {
        usleep(1000000);
    }
}