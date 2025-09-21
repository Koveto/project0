#include <stdint.h>

#define DISPLAY_SPI    spi0
#define DISPLAY_WIDTH  176
#define DISPLAY_HEIGHT 220

#define DISPLAY_CS     17
#define DISPLAY_RS     20
#define DISPLAY_RST    21
#define DISPLAY_CLK    18
#define DISPLAY_SDI    19
#define DISPLAY_LED    22

void display_init(void);
void display_draw_pixel(uint16_t x, uint16_t y, uint16_t color);
void display_fill_screen(uint16_t color);