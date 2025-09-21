#include "display.h"

#include "pico/stdlib.h"
#include "hardware/spi.h"
#include "hardware/gpio.h"

static inline void write_command(uint16_t cmd);
static inline void write_data(uint16_t data);
static inline void write_reg(uint16_t reg, uint16_t data);

void display_init(void)
{
    // Init GPIOs
    gpio_init(DISPLAY_CS);
    gpio_set_dir(DISPLAY_CS, GPIO_OUT);
    gpio_init(DISPLAY_RST);
    gpio_set_dir(DISPLAY_RST, GPIO_OUT);
    gpio_init(DISPLAY_RS);
    gpio_set_dir(DISPLAY_RS, GPIO_OUT);
    gpio_init(DISPLAY_LED);
    gpio_set_dir(DISPLAY_LED, GPIO_OUT);
    gpio_put(DISPLAY_LED, 1); // backlight on

    // Init SPI
    spi_init(DISPLAY_SPI, 10 * 1000 * 1000); // 10 MHz
    gpio_set_function(DISPLAY_CLK, GPIO_FUNC_SPI);
    gpio_set_function(DISPLAY_SDI, GPIO_FUNC_SPI);

    // Reset sequence
    gpio_put(DISPLAY_RST, 0);
    sleep_ms(10);
    gpio_put(DISPLAY_RST, 1);
    sleep_ms(50);

    // Power-on sequence
    write_reg(0x10, 0x0000);
    write_reg(0x11, 0x0000);
    write_reg(0x12, 0x0000);
    write_reg(0x13, 0x0000);
    write_reg(0x14, 0x0000);
    sleep_ms(40);

    write_reg(0x11, 0x0018);
    write_reg(0x12, 0x6121);
    write_reg(0x13, 0x006F);
    write_reg(0x14, 0x495F);
    write_reg(0x10, 0x0800);
    sleep_ms(10);
    write_reg(0x11, 0x103B);
    sleep_ms(50);

    // Display settings
    write_reg(0x01, 0x011C);
    write_reg(0x02, 0x0100);
    write_reg(0x03, 0x1030);
    write_reg(0x07, 0x0000);
    write_reg(0x08, 0x0808);
    write_reg(0x0B, 0x1100);
    write_reg(0x0C, 0x0000);
    write_reg(0x0F, 0x0D01);
    write_reg(0x15, 0x0020);
    write_reg(0x20, 0x0000);
    write_reg(0x21, 0x0000);

    // GRAM area
    write_reg(0x30, 0x0000);
    write_reg(0x31, 0x00DB);
    write_reg(0x32, 0x0000);
    write_reg(0x33, 0x0000);
    write_reg(0x34, 0x00DB);
    write_reg(0x35, 0x0000);
    write_reg(0x36, 0x00AF);
    write_reg(0x37, 0x0000);
    write_reg(0x38, 0x00DB);
    write_reg(0x39, 0x0000);

    // Gamma
    write_reg(0x50, 0x0000);
    write_reg(0x51, 0x0808);
    write_reg(0x52, 0x080A);
    write_reg(0x53, 0x000A);
    write_reg(0x54, 0x0A08);
    write_reg(0x55, 0x0808);
    write_reg(0x56, 0x0000);
    write_reg(0x57, 0x0A00);
    write_reg(0x58, 0x0710);
    write_reg(0x59, 0x0710);

    // Turn on display
    write_reg(0x08, 0x0012);
    sleep_ms(50);
    write_reg(0x07, 0x1017);
}

void display_draw_pixel(uint16_t x, uint16_t y, uint16_t color)
{
    if ((x >= DISPLAY_WIDTH) || (y >= DISPLAY_HEIGHT)) return;
    write_reg(0x20, x);
    write_reg(0x21, y);
    write_command(0x22);
    write_data(color);    
}

void display_fill_screen(uint16_t color)
{
    write_reg(0x36, DISPLAY_WIDTH - 1);
    write_reg(0x37, 0);
    write_reg(0x38, DISPLAY_HEIGHT - 1);
    write_reg(0x39, 0);

    write_reg(0x20, 0);
    write_reg(0x21, 0);
    write_command(0x22);

    for (uint32_t i = 0; i < DISPLAY_WIDTH * DISPLAY_HEIGHT; i++)
    {
        write_data(color);
    }
}

static inline void write_command(uint16_t cmd)
{
    gpio_put(DISPLAY_RS, 0);
    gpio_put(DISPLAY_CS, 0);
    uint8_t buf[2] = {cmd >> 8, cmd & 0xFF};
    spi_write_blocking(DISPLAY_SPI, buf, 2);
    gpio_put(DISPLAY_CS, 1);
}

static inline void write_data(uint16_t data)
{
    gpio_put(DISPLAY_RS, 1);
    gpio_put(DISPLAY_CS, 0);
    uint8_t buf[2] = {data >> 8, data & 0xFF};
    spi_write_blocking(DISPLAY_SPI, buf, 2);
    gpio_put(DISPLAY_CS, 1);
}

static inline void write_reg(uint16_t reg, uint16_t data)
{
    write_command(reg);
    write_data(data);
}