#include <stdio.h>

#include "pico/stdlib.h"
#include "hardware/spi.h"
#include "hardware/gpio.h"

#include "display.h"
#include "input.h"

int main()
{
    stdio_init_all();

    display_init();
    input_init();

    while (true)
    {
        if (input_is_pressed(BUTTON_UP)) {
            display_fill_screen(0xF800); // Red
        } else if (input_is_pressed(BUTTON_DOWN)) {
            display_fill_screen(0x07E0); // Green
        } else if (input_is_pressed(BUTTON_LEFT)) {
            display_fill_screen(0x001F); // Blue
        } else if (input_is_pressed(BUTTON_RIGHT)) {
            display_fill_screen(0xFFE0); // Yellow
        } else if (input_is_pressed(BUTTON_A)) {
            display_fill_screen(0xF81F); // Magenta
        } else if (input_is_pressed(BUTTON_B)) {
            display_fill_screen(0x07FF); // Cyan
        } else if (input_is_pressed(BUTTON_X)) {
            display_fill_screen(0xFFFF); // White
        } else if (input_is_pressed(BUTTON_Y)) {
            display_fill_screen(0x0000); // Black
        } else {
            display_fill_screen(0x0F0F);
        }

        sleep_ms(100);
    }

    return 0;
    
}