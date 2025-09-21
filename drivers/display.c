/** @file  display.c
 *
 * @brief Implementation of ILI9225 display control.
 *
 * @par
 */

#include "display.h"
#include "display_config.h"
#include "gpio.h"
#include "spi.h"
#include "pico/stdlib.h"

static uint16_t framebuffer[DISPLAY_WIDTH * DISPLAY_HEIGHT];

/**
 * @brief Send a command to the ILI9225 display.
 *
 * Sets RS low to indicate a command, pulls CS low to begin transmission,
 * sends the 16-bit command via SPI, then releases CS.
 *
 * @param[in] cmd The 16-bit command to send.
 */
static void display_write_command(uint16_t cmd);

/**
 * @brief Send data to the ILI9225 display.
 *
 * Sets RS high to indicate data, pulls CS low to begin transmission,
 * sends the 16-bit data via SPI, then releases CS.
 *
 * @param[in] data The 16-bit data to send.
 */
static void display_write_data(uint16_t data);

void display_init(void)
{
    gpio_configure_output(PIN_CS);
    gpio_configure_output(PIN_RS);
    gpio_configure_output(PIN_RST);
    gpio_configure_output(PIN_LED);

    gpio_set(PIN_RST, false);
    sleep_ms(50);
    gpio_set(PIN_RST, true);
    sleep_ms(50);

    gpio_set(PIN_LED, true);

    spi_configure(1000 * 1000); // 1 MHz
    gpio_assign_function(PIN_CLK, GPIO_FUNC_SPI);
    gpio_assign_function(PIN_SDI, GPIO_FUNC_SPI);
    spi_set_format_wrapper();

    // ILI9225 initialization sequence
    display_write_command(0x10); display_write_data(0x0000); // Power Control 1
    display_write_command(0x11); display_write_data(0x0000); // Power Control 2
    display_write_command(0x12); display_write_data(0x0000); // Power Control 3
    display_write_command(0x13); display_write_data(0x0000); // Power Control 4
    display_write_command(0x14); display_write_data(0x0000); // Power Control 5
    sleep_ms(40);

    display_write_command(0x11); display_write_data(0x0018); // Power Control 2
    display_write_command(0x12); display_write_data(0x6121); // Power Control 3
    display_write_command(0x13); display_write_data(0x006F); // Power Control 4
    display_write_command(0x14); display_write_data(0x495F); // Power Control 5
    display_write_command(0x10); display_write_data(0x0800); // Power Control 1
    sleep_ms(10);

    display_write_command(0x01); display_write_data(0x011C); // Driver Output Control
    display_write_command(0x02); display_write_data(0x0100); // LCD Driving Control
    display_write_command(0x03); display_write_data(0x1030); // Entry Mode
    display_write_command(0x07); display_write_data(0x0000); // Display Control
    display_write_command(0x08); display_write_data(0x0808); // Blank Period Control
    display_write_command(0x0B); display_write_data(0x1100); // Frame Cycle Control
    display_write_command(0x0C); display_write_data(0x0000); // Interface Control
    display_write_command(0x0F); display_write_data(0x0D01); // Power Control 6

    // Set window and RAM address
    display_write_command(0x20); display_write_data(0x0000); // GRAM Address X
    display_write_command(0x21); display_write_data(0x0000); // GRAM Address Y
    display_write_command(0x30); display_write_data(0x0000); // Window X Start
    display_write_command(0x31); display_write_data(DISPLAY_WIDTH - 1); // Window X End
    display_write_command(0x32); display_write_data(0x0000); // Window Y Start
    display_write_command(0x33); display_write_data(DISPLAY_HEIGHT - 1); // Window Y End

    // Turn on display
    display_write_command(0x07); display_write_data(0x1017); // Display Control

}

void display_draw_frame(void)
{
    // Set GRAM address to (0,0)
    display_write_command(0x20); display_write_data(0x0000); // X
    display_write_command(0x21); display_write_data(0x0000); // Y

    // Start writing to GRAM
    display_write_command(0x22);

    for (int i = 0; i < DISPLAY_WIDTH * DISPLAY_HEIGHT; ++i) 
    {
        display_write_data(framebuffer[i]);
    }
}

void display_fill_color(uint16_t color)
{
    for (int i = 0; i < DISPLAY_WIDTH * DISPLAY_HEIGHT; ++i) 
    {
        framebuffer[i] = color;
    }
}

void display_draw_rect(int x, int y, int width, int height, uint16_t color)
{
    for (int row = y; row < y + height; ++row) 
    {
        for (int col = x; col < x + width; ++col) 
        {
            if (row >= 0 && row < DISPLAY_HEIGHT && col >= 0 && col < DISPLAY_WIDTH) 
            {
                framebuffer[row * DISPLAY_WIDTH + col] = color;
            }
        }
    }
}

static void display_write_command(uint16_t cmd)
{
    gpio_set(PIN_RS, false);      // RS low for command
    gpio_set(PIN_CS, false);      // CS low to start transmission
    spi_write16(cmd);             // Send command
    gpio_set(PIN_CS, true);       // CS high to end transmission
}

static void display_write_data(uint16_t data)
{
    gpio_set(PIN_RS, true);       // RS high for data
    gpio_set(PIN_CS, false);      // CS low to start transmission
    spi_write16(data);            // Send data
    gpio_set(PIN_CS, true);       // CS high to end transmission
}

/*** end of file ***/
