/** @file  gpio.h
 *
 * @brief GPIO control interface.
 *
 * @par
 */

#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>
#include <stdbool.h>
#include "hardware/gpio.h"

/**
 * @brief Configure a GPIO pin as output.
 *
 * @param[in] pin The GPIO pin number.
 */
void gpio_configure_output(uint8_t pin);

/**
 * @brief Set the logic level of a GPIO pin.
 *
 * @param[in] pin   The GPIO pin number.
 * @param[in] high  true to set high, false to set low.
 */
void gpio_set(uint8_t pin, bool high);

/**
 * @brief Set the function of a GPIO pin (e.g., SPI).
 *
 * @param[in] pin      The GPIO pin number.
 * @param[in] function The function to assign (e.g., GPIO_FUNC_SPI).
 */
void gpio_assign_function(uint pin, gpio_function_t fn);

#endif /* GPIO_H */

/*** end of file ***/
