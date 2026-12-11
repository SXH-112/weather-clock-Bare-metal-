#include "st7789.h"
#include "image.h"

void WelcomePage_display(void)
{
	const uint16_t color_bg=mkcolor(255,255,255);//初始化清屏
	st7789_fill_color(0,0,ST7789_WIDTH-1,ST7789_HEIGHT-1,color_bg);
	st7789_draw_image_from_W25Q64(0,0,240,320,0x000000);
}










