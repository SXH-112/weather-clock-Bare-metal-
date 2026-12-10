#ifndef __ST7789_H__
#define __ST7789_H__

#include <stdbool.h>
#include <stdint.h>
#include "font.h"
#include "image.h"
#include "esp_at.h"

#define ST7789_WIDTH    240
#define ST7789_HEIGHT   320
#define BLACK   0x0000
#define WHITE   0xFFFF
#define BLUE    0x001F
#define RED     0xF800
#define GREEN   0x07E0
#define YELLOW  0xFFE0
#define ORANGE  0xFC00
#define CYAN    0x07FF

#define mkcolor(r, g, b) (((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3))

void st7789_init(void);
void st7789_fill_color(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint16_t color);
void st7789_write_string(uint16_t x, uint16_t y, const char *str, uint16_t color, uint16_t bg_color, const font_t *font);
void st7789_draw_image(uint16_t x, uint16_t y, const image_t *image);
//void st7789_show_clock(esp_date_time_t *t, float temp, float hum);
void st7789_draw_image_from_W25Q64(uint16_t x, uint16_t y,  uint16_t width, uint16_t height, uint32_t start_addr);
void st7789_draw_image_from_W25Q64_1(uint16_t x, uint16_t y,  uint16_t width, uint16_t height, uint32_t start_addr);


#endif /* __ST7789_H__ */
