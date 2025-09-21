/** @file  spi.h
 *
 * @brief SPI communication interface.
 *
 * @par
 */

#ifndef SPI_H
#define SPI_H

#include <stdint.h>

/**
 * @brief Initialize the SPI peripheral with a given baud rate.
 *
 * This function sets up the SPI interface (spi0) with the specified baud rate.
 * It must be called before any SPI data transmission.
 *
 * @param[in] baudrate The desired SPI clock rate in Hz (e.g., 1000000 for 1 MHz).
 */
void spi_configure(uint32_t baudrate);

/**
 * @brief Configure the SPI data format.
 *
 * Sets the SPI interface to use:
 * - 8-bit data size
 * - Clock polarity: CPOL = 0
 * - Clock phase: CPHA = 0
 * - MSB-first transmission
 *
 * This configuration matches the ILI9225 display requirements.
 */
void spi_set_format_wrapper(void);

/**
 * @brief Send a 16-bit value over SPI.
 *
 * @param[in] data The 16-bit value to transmit.
 */
void spi_write16(uint16_t data);

#endif /* SPI_H */

/*** end of file ***/