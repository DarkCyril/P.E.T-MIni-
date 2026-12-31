#ifndef PET_MINI_ST7789_H
#define PET_MINI_ST7789_H

#include <stdint.h>
#include <stdbool.h>

void st7789_reset(void); 
void GPIO_SetUp(void);
void SPI_Setup(void);
void st7789_transmit(uint8_t val);
void st7789_write_byte(bool isData, uint8_t var);

#endif // PET_MINI_ST7789_H 