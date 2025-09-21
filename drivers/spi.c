/** @file  spi.c
 *
 * @brief SPI communication implementation.
 *
 * @par
 */

#include "spi.h"
#include <stdint.h>
#include "hardware/spi.h"

void spi_configure(uint32_t baudrate)
{
    spi_init(spi0, baudrate);
}

void spi_set_format_wrapper()
{
    spi_set_format(spi0, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);
}

void spi_write16(uint16_t data) 
{
    uint8_t buf[2] = { data >> 8, data & 0xFF };
    spi_write_blocking(spi0, buf, 2);
}

/*** end of file ***/