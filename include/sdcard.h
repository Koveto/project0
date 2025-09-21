/** @file  sdcard.h
 *
 * @brief Interface for microSD card communication.
 *
 * @par
 */

#ifndef SDCARD_H
#define SDCARD_H

/**
 * @brief Initialize SPI and mount the SD card.
 */
void sdcard_init(void);

/**
 * @brief Load game data from SD card.
 */
void sdcard_load_game_data(void);

#endif /* SDCARD_H */

/*** end of file ***/
