/** @file  input.c
 *
 * @brief Implementation of input module for GPIO button handling.
 *
 * @par
 * This module sets up GPIO pins for push buttons using internal pull-up resistors.
 * It provides a function to check whether a button is currently pressed.
 */

// Includes
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "input.h"

// Defines
#define BUTTON_COUNT 8

// Static variables
static const uint8_t BUTTON_PINS[BUTTON_COUNT] = {
    2, // BUTTON_UP
    3, // BUTTON_DOWN
    4, // BUTTON_LEFT
    5, // BUTTON_RIGHT
    6, // BUTTON_A
    7, // BUTTON_B
    8, // BUTTON_X
    9  // BUTTON_Y
};

// Static function definitions
/**
 * @brief Validate button index.
 *
 * @param index Button index to check.
 * @return true if index is valid, false otherwise.
 */
static bool is_valid_index(uint8_t index) {
    return index < BUTTON_COUNT;
}

// Public Function definitions
void input_init(void) {
    for (uint8_t i = 0; i < BUTTON_COUNT; ++i) {
        gpio_init(BUTTON_PINS[i]);
        gpio_set_dir(BUTTON_PINS[i], GPIO_IN);
        gpio_pull_up(BUTTON_PINS[i]); // active-low: pressed = LOW
    }
}

bool input_is_pressed(uint8_t index) {
    if (!is_valid_index(index)) return false;
    return gpio_get(BUTTON_PINS[index]) == 0; // LOW means pressed
}

/*** end of file ***/