/** @file  display.h
 *
 * @brief Interface for ILI9225 display control.
 *
 * @par
 */

#ifndef DISPLAY_H
#define DISPLAY_H

#include <stdint.h>

#define DISPLAY_WIDTH    176
#define DISPLAY_HEIGHT   220

/**
 * @brief Initialize the ILI9225 display.
 */
void display_init(void);

/**
 * @brief Draw a full frame to the display.
 */
void display_draw_frame(void);

/**
 * @brief Fill the entire framebuffer with a solid color.
 *
 * @param[in] color RGB565 color value to fill the screen with.
 */
void display_fill_color(uint16_t color);

/**
 * @brief Draw a filled rectangle into the framebuffer.
 *
 * @param[in] x      Top-left x-coordinate.
 * @param[in] y      Top-left y-coordinate.
 * @param[in] width  Width of the rectangle.
 * @param[in] height Height of the rectangle.
 * @param[in] color  RGB565 color to fill.
 */
void display_draw_rect(int x, int y, int width, int height, uint16_t color);

#endif /* DISPLAY_H */

/*** end of file ***/
