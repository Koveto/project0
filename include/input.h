/** @file  input.h
 *
 * @brief Input module for handling GPIO button presses.
 *
 * @par
 * This module initializes GPIO pins connected to push buttons and provides
 * functions to query their state. Buttons are configured with internal pull-up
 * resistors and are active-low (pressed = 0).
 */

#ifndef INPUT_H
#define INPUT_H

#include <stdint.h>
#include <stdbool.h>

// Button index definitions
#define BUTTON_UP     0
#define BUTTON_DOWN   1
#define BUTTON_LEFT   2
#define BUTTON_RIGHT  3
#define BUTTON_A      4
#define BUTTON_B      5
#define BUTTON_X      6
#define BUTTON_Y      7

/**
 * @brief Initialize all button GPIO pins.
 *
 * Configures each button pin as input and enables internal pull-up resistors.
 * This must be called once during program startup before reading button states.
 */
void input_init(void);

/**
 * @brief Check if a specific button is pressed.
 *
 * @param index Button index (use BUTTON_* macros).
 * @return true if the button is pressed, false otherwise.
 */
bool input_is_pressed(uint8_t index);

#endif /* INPUT_H */

/*** end of file ***/