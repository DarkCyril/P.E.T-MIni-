#ifndef PET_MINI_ST7789_H
#define PET_MINI_ST7789_H

#include <stdint.h>
#include <stdbool.h>

// RGB565 colors
#define ST7789_RED    0xF800
#define ST7789_GREEN  0x07E0
#define ST7789_BLUE   0x001F
#define ST7789_BLack  0x0000
#define ST7789_WHITE  0xFFFF

//COlor offset
#define color_offset_adj 1

void st7789_reset(void); 
void GPIO_SetUp(void);
void SPI_Setup(void);
void st7789_transmit(uint8_t val);
void st7789_write_byte(bool isData, uint8_t var);
uint16_t draw_rect( uint16_t x,
                    uint16_t y,
                    uint16_t x1,
                    uint16_t y1,
                    uint16_t color );
void st7789_init(void);

#endif // PET_MINI_ST7789_H 