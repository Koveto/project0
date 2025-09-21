#include <stdio.h>

#include "pico/stdlib.h"
#include "hardware/spi.h"
#include "hardware/gpio.h"

#include "display.h"

int main()
{
    stdio_init_all();

    display_init();

    // Test color fill: red, green, blue cycling
    while (true)
    {
        display_fill_screen(0xF800); // Red
        sleep_ms(1000);
        display_fill_screen(0x07E0); // Green
        sleep_ms(1000);
        display_fill_screen(0x001F); // Blue
        sleep_ms(1000);
    }
    
    return 0;
    
}