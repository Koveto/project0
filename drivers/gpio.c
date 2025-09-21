/** @file  gpio.c
 *
 * @brief GPIO control implementation.
 *
 * @par
 */

#include "gpio.h"
#include "hardware/gpio.h"

void gpio_configure_output(uint8_t pin)
{
    gpio_init(pin);
    gpio_set_dir(pin, GPIO_OUT);
}

void gpio_set(uint8_t pin, bool high)
{
    gpio_put(pin, high);
}

void gpio_assign_function(uint pin, gpio_function_t fn)
{
    gpio_set_function(pin, fn); // SDK call
}

/*** end of file ***/
