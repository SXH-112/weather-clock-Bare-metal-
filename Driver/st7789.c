#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include "stm32f10x.h" 
#include "Delay.h"
#include "st7789.h"
#include "font.h"
#include "image.h"
#include "usart.h"
#include "esp_at.h"
#include "cpu_tick.h"

static uint8_t buffer[16384 ]; 
const char *week_eng[] = {"","Mon","Tue","Wed","Thu","Fri","Sat","Sun"};
// CLK  PA5
// MOSI  PA7
// MISO  PB6
// CS  PB0
// RESET  PB1
// DC  PB5
// BL  PB3
#define BLACK   0x0000
#define WHITE   0xFFFF
#define BLUE    0x001F
#define RED     0xF800
#define GREEN   0x07E0
#define YELLOW  0xFFE0
#define ORANGE  0xFC00
#define CYAN    0x07FF
#define CS_PORT     GPIOB
#define CS_PIN      GPIO_Pin_0
#define RESET_PORT  GPIOB
#define RESET_PIN   GPIO_Pin_1
#define DC_PORT     GPIOB
#define DC_PIN      GPIO_Pin_5
#define BL_PORT     GPIOB
#define BL_PIN      GPIO_Pin_3



static void st7789_init_display(void);

void st7789_init(void)
{
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1,ENABLE); 
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1,ENABLE);
	
    GPIO_InitTypeDef GPIO_InitStruct;
	DMA_InitTypeDef DMA_InitStructure;
	
	DMA_DeInit(DMA1_Channel3);
	DMA_InitStructure.DMA_MemoryBaseAddr=(uint32_t)buffer;
	DMA_InitStructure.DMA_MemoryDataSize=DMA_MemoryDataSize_Byte;
	DMA_InitStructure.DMA_MemoryInc=DMA_MemoryInc_Enable;
	DMA_InitStructure.DMA_PeripheralBaseAddr=(uint32_t)&SPI1->DR;
	DMA_InitStructure.DMA_PeripheralDataSize=DMA_PeripheralDataSize_Byte;
	DMA_InitStructure.DMA_PeripheralInc=DMA_PeripheralInc_Disable;
	DMA_InitStructure.DMA_M2M=DMA_M2M_Disable;
	DMA_InitStructure.DMA_BufferSize=16384;
	DMA_InitStructure.DMA_DIR=DMA_DIR_PeripheralDST;
	DMA_InitStructure.DMA_Priority=DMA_Priority_High;
	DMA_Init(DMA1_Channel3, &DMA_InitStructure);
	
	
	
	
	GPIO_InitStruct.GPIO_Pin = CS_PIN|RESET_PIN|DC_PIN|BL_PIN;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(CS_PORT, &GPIO_InitStruct);
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_7;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStruct);
	
	SPI_InitTypeDef  SPI_InitStruct;
	SPI_StructInit(&SPI_InitStruct);
    SPI_InitStruct.SPI_Direction = SPI_Direction_2Lines_FullDuplex;
    SPI_InitStruct.SPI_Mode = SPI_Mode_Master;
    SPI_InitStruct.SPI_DataSize = SPI_DataSize_8b;
    SPI_InitStruct.SPI_CPOL = SPI_CPOL_Low;
    SPI_InitStruct.SPI_CPHA = SPI_CPHA_1Edge;
    SPI_InitStruct.SPI_NSS = SPI_NSS_Soft;
    SPI_InitStruct.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_2;
    SPI_InitStruct.SPI_FirstBit = SPI_FirstBit_MSB;
    SPI_Init(SPI1, &SPI_InitStruct);
	
    SPI_Cmd(SPI1, ENABLE);
	
	GPIO_SetBits(CS_PORT, CS_PIN|RESET_PIN|DC_PIN|BL_PIN);
    GPIO_ResetBits(BL_PORT, BL_PIN);
	
    
    st7789_init_display();
}

static void st7789_write_register(uint8_t reg, uint8_t data[], uint16_t length)
{
    GPIO_ResetBits(CS_PORT, CS_PIN);
    
    GPIO_ResetBits(DC_PORT, DC_PIN);
    SPI_I2S_SendData(SPI1,reg);
    while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET);
    while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_BSY) != RESET);
    
    GPIO_SetBits(DC_PORT, DC_PIN);
    for (uint16_t i = 0; i < length; i++)
    {
        SPI_I2S_SendData(SPI1, data[i]);
        while (!SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE));
    }
    while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_BSY) != RESET);
    
    GPIO_SetBits(CS_PORT, CS_PIN);
}

static void st7789_reset(void)
{
    GPIO_ResetBits(RESET_PORT, RESET_PIN);
   cpu_delay_us(20);
    GPIO_SetBits(RESET_PORT, RESET_PIN);
   cpu_delay_ms(120);
}

static void st7789_set_backlight(bool on)
{
    GPIO_WriteBit(BL_PORT, BL_PIN, on ? Bit_SET : Bit_RESET);
}

static void st7789_init_display(void)
{
    st7789_reset();
    
    st7789_write_register(0x11, NULL, 0);
    cpu_delay_ms(5);
    
    st7789_write_register(0x36, (uint8_t[]){0x00}, 1);
    st7789_write_register(0x3A, (uint8_t[]){0x55}, 1);
    st7789_write_register(0xB7, (uint8_t[]){0x46}, 1);
    st7789_write_register(0xBB, (uint8_t[]){0x1B}, 1);
    st7789_write_register(0xC0, (uint8_t[]){0x2C}, 1);
    st7789_write_register(0xC2, (uint8_t[]){0x01}, 1);
    st7789_write_register(0xC4, (uint8_t[]){0x20}, 1);
    st7789_write_register(0xC6, (uint8_t[]){0x0F}, 1);
    st7789_write_register(0xD0, (uint8_t[]){0xA4,0xA1}, 2);
    st7789_write_register(0xD6, (uint8_t[]){0xA1}, 1);
    st7789_write_register(0xE0, (uint8_t[]){0xF0,0x00,0x06,0x04,0x05,0x05,0x31,0x44,0x48,0x36,0x12,0x12,0x2B,0x34}, 14);
    st7789_write_register(0xE0, (uint8_t[]){0xF0,0x0B,0x0F,0x0F,0x0D,0x26,0x31,0x43,0x47,0x38,0x14,0x14,0x2C,0x32}, 14);
    st7789_write_register(0x20, NULL, 0);//0x21 = INVON 开启反色显示
    st7789_write_register(0x29, NULL, 0);
    
    st7789_fill_color(0, 0, ST7789_WIDTH - 1, ST7789_HEIGHT - 1, 0x0000);
    st7789_set_backlight(true);
}

static bool in_screen_range(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2)
{
    if (x1 >= ST7789_WIDTH || y1 >= ST7789_HEIGHT)
        return false;
    if (x2 >= ST7789_WIDTH || y2 >= ST7789_HEIGHT)
        return false;
    if (x1 > x2 || y1 > y2)
        return false;

    return true;
}

static void st7789_set_range_and_prepare_gram(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2)
{
    st7789_write_register(0x2A, (uint8_t[]){(x1 >> 8) & 0xff, x1 & 0xff, (x2 >> 8) & 0xff, x2 & 0xff}, 4);
    st7789_write_register(0x2B, (uint8_t[]){(y1 >> 8) & 0xff, y1 & 0xff, (y2 >> 8) & 0xff, y2 & 0xff}, 4);
    st7789_write_register(0x2C, NULL, 0);
}

void st7789_fill_color(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color)
{
    if (!in_screen_range(x1, y1, x2, y2))
        return;
    
    st7789_set_range_and_prepare_gram(x1, y1, x2, y2);
    
    uint8_t color_data[2] = {(color >> 8) & 0xff, color & 0xff};
    uint32_t pixels = (x2 - x1 + 1) * (y2 - y1 + 1);

    GPIO_ResetBits(CS_PORT, CS_PIN);
    GPIO_SetBits(DC_PORT, DC_PIN);
    for (uint32_t i = 0; i < pixels; i++)
    {
        SPI_I2S_SendData(SPI1, color_data[0]);
        while (SPI_I2S_GetFlagStatus(SPI1,SPI_I2S_FLAG_TXE) == RESET);
        SPI_I2S_SendData(SPI1, color_data[1]);
        while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET);
    }
    while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_BSY) != RESET);
    GPIO_SetBits(CS_PORT, CS_PIN);
}

static void st7789_draw_font(uint16_t x, uint16_t y, uint16_t width, uint16_t height, const uint8_t *model, uint16_t color, uint16_t bg_color)
{
    uint16_t bytes_per_row = (width + 7) / 8;
    uint8_t color_data[2] = {(color >> 8) & 0xff, color & 0xff};
    uint8_t bg_color_data[2] = {(bg_color >> 8) & 0xff, bg_color & 0xff};
    
    st7789_set_range_and_prepare_gram(x, y, x + width - 1, y + height - 1);
    
    GPIO_ResetBits(CS_PORT, CS_PIN);
    GPIO_SetBits(DC_PORT, DC_PIN);
	for (uint16_t row = 0; row < height; row++)
	{
		const uint8_t *row_data = model + row * bytes_per_row;
		for (uint16_t col = 0; col < width; col++)
		{
			uint8_t pixel = row_data[col / 8] & (1 << (7 - col % 8));
			if (pixel)
            {
                SPI_I2S_SendData(SPI1, color_data[0]);
                while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET);
                SPI_I2S_SendData(SPI1, color_data[1]);
                while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET);
            }
            else
            {
                SPI_I2S_SendData(SPI1, bg_color_data[0]);
                while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET);
                SPI_I2S_SendData(SPI1, bg_color_data[1]);
                while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET);
            }
		}
	}
    while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_BSY) != RESET);
    GPIO_SetBits(CS_PORT, CS_PIN);
}

static void st7789_write_ascii(uint16_t x, uint16_t y, const char ch, uint16_t color, uint16_t bg_color, const font_t *font)
{
    if (font == NULL)
        return;
    
    uint16_t fheight = font->size, fwidth = font->size / 2;
    if (!in_screen_range(x, y, x + fwidth - 1, y + fheight - 1))
        return;
    
    if (ch < 0x20 || ch > 0x7E)
        return;
    
    uint16_t bytes_per_row = (fwidth + 7) / 8;
	const uint8_t *model = font->ascii_model + (ch - ' ') * fheight * bytes_per_row;//老师在讲的时候对取模这一部分封装出来了 后期完善的时候再做
    st7789_draw_font(x, y, fwidth, fheight, model, color, bg_color);
}

static void st7789_write_chinese(uint16_t x, uint16_t y, const char *ch, uint16_t color, uint16_t bg_color, const font_t *font)
{
    if (ch == NULL || font == NULL)
        return;

    uint16_t fheight = font->size, fwidth = font->size;
    if (!in_screen_range(x, y, x + fwidth - 1, y + fheight - 1))
        return;
    
    const font_chinese_t *c = font->chinese;
    for (; c->name != NULL; c++)
    {
        if (strcmp(c->name, ch) == 0)
            break;
    }
    if (c->name == NULL)
        return;
    
    st7789_draw_font(x, y, fwidth, fheight, c->model, color, bg_color);
}

static bool is_gb2312(char ch)
{
    return ((unsigned char)ch >= 0xA1 && (unsigned char)ch <= 0xF7);
}

//static int utf8_char_length(const char *str)
//{
//    if ((*str & 0x80) == 0) return 1; // 1 byte
//    if ((*str & 0xE0) == 0xC0) return 2; // 2 bytes
//    if ((*str & 0xF0) == 0xE0) return 3; // 3 bytes
//    if ((*str & 0xF8) == 0xF0) return 4; // 4 bytes
//    return -1; // Invalid UTF-8
//}

void st7789_write_string(uint16_t x, uint16_t y, const char *str, uint16_t color, uint16_t bg_color, const font_t *font)
{
    while (*str)
    {
        // int len = utf8_char_length(*str);
        int len = is_gb2312(*str) ? 2 : 1;
        if (len <= 0)
        {
            str++;
            continue;
        }
        else if (len == 1)
        {
            st7789_write_ascii(x, y, *str, color, bg_color, font);
            str++;
            x += font->size / 2;
        }
        else
        {
            char ch[5];
            strncpy(ch, str, len);
            st7789_write_chinese(x, y, ch, color, bg_color, font);
            str += len;
            x += font->size;
        }
    }
}

void st7789_draw_image(uint16_t x, uint16_t y, const image_t *image)
{
    if (x >= ST7789_WIDTH || y >= ST7789_HEIGHT || 
        x + image->width - 1 >= ST7789_WIDTH || y + image->height - 1 >= ST7789_HEIGHT)
        return;
    
    st7789_set_range_and_prepare_gram(x, y, x + image->width - 1, y + image->height - 1);
    
    GPIO_ResetBits(CS_PORT, CS_PIN);
    GPIO_SetBits(DC_PORT, DC_PIN);
    uint32_t size = image->width * image->height * 2;
    const uint8_t *data = image->data;
	for (uint32_t i = 0; i < size; i += 2)
	{
        SPI_I2S_SendData(SPI1, data[i + 1]);
        while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET);
        SPI_I2S_SendData(SPI1, data[i]);
        while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET);
	}
    while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_BSY) != RESET);
    GPIO_SetBits(CS_PORT, CS_PIN);
}

//void st7789_draw_image_from_W25Q64_1(uint16_t x, uint16_t y,  uint16_t width, uint16_t height, uint32_t start_addr)
//{
//    if (x >= ST7789_WIDTH || y >= ST7789_HEIGHT || 
//        x + width - 1 >= ST7789_WIDTH || y + height - 1 >= ST7789_HEIGHT)
//        return;
//    
//    st7789_set_range_and_prepare_gram(x, y, x + width - 1, y + height - 1);
//    
//    GPIO_ResetBits(CS_PORT, CS_PIN);
//    GPIO_SetBits(DC_PORT, DC_PIN);
//	
//	uint32_t size = width * height * 2;
//    uint32_t current_addr = start_addr;
//    
//	
//	for (uint32_t j = 0; j < size; j += 16384 )
//	{
//		uint32_t read_len = (size - j) >= 16384  ? 16384  : (size - j);
//		W25Q64_ReadData(current_addr,buffer,read_len);
//	
//	for (uint32_t i = 0; i < read_len; i += 2)
//	{
//        SPI_I2S_SendData(SPI1, buffer[i + 1]);
//        while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET);
//        SPI_I2S_SendData(SPI1, buffer[i]);
//        while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET);
//	}
//	current_addr += read_len;
//}
//    while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_BSY) != RESET);
//    GPIO_SetBits(CS_PORT, CS_PIN);
//}

void st7789_draw_image_from_W25Q64(uint16_t x, uint16_t y,  uint16_t width, uint16_t height, uint32_t start_addr)
{
    if (x >= ST7789_WIDTH || y >= ST7789_HEIGHT || 
        x + width - 1 >= ST7789_WIDTH || y + height - 1 >= ST7789_HEIGHT)
        return;
    
    st7789_set_range_and_prepare_gram(x, y, x + width - 1, y + height - 1);
    
    GPIO_ResetBits(CS_PORT, CS_PIN);
    GPIO_SetBits(DC_PORT, DC_PIN);
	
	uint32_t size = width * height * 2;
    uint32_t current_addr = start_addr;
    
	
	for (uint32_t j = 0; j < size; j += 16384 )
	{
		uint32_t read_len = (size - j) >= 16384  ? 16384  : (size - j);
		W25Q64_ReadData(current_addr,buffer,read_len);
		
		for(uint32_t i = 0; i < read_len; i += 2) 
		{
			uint8_t temp = buffer[i];
			buffer[i] = buffer[i+1];
			buffer[i+1] = temp;
		}
		
		DMA_Cmd(DMA1_Channel3, DISABLE);
		DMA_SetCurrDataCounter(DMA1_Channel3, read_len);
		DMA_Cmd(DMA1_Channel3, ENABLE);
		
		SPI_I2S_DMACmd(SPI1,SPI_I2S_DMAReq_Tx,ENABLE);
		
		while (DMA_GetFlagStatus(DMA1_FLAG_TC3) == RESET);
		
		DMA_ClearFlag(DMA1_FLAG_TC3);
        SPI_I2S_DMACmd(SPI1, SPI_I2S_DMAReq_Tx, DISABLE);
		
		current_addr += read_len;
}
    while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_BSY) != RESET);
    GPIO_SetBits(CS_PORT, CS_PIN);
}

void st7789_show_clock(esp_date_time_t *t, float temp, float hum)
{
//    char buf[32];

//    // 年月日
//    sprintf(buf, "%04d-%02d-%02d", t->year, t->month, t->day);
//    st7789_write_string(10, 10, buf, WHITE, BLACK, &font_16);

//    // 英文星期
//    if(t->weekday >=1 && t->weekday <=7)
//    {
//        sprintf(buf, "%s", week_eng[t->weekday]);
//    }
//    else
//    {
//        sprintf(buf, "Err");
//    }
//    st7789_write_string(140, 10, buf, YELLOW, BLACK, &font_16);

//    // 时分秒
//    sprintf(buf, "%02d:%02d:%02d", t->hour, t->minute, t->second);
////    st7789_write_string(10, 40, buf, GREEN, BLACK, &font_48);

//    // 温湿度
//    sprintf(buf, "T:%.1f C", temp);
//    st7789_write_string(10, 80, buf, CYAN, BLACK, &font_16);

//    sprintf(buf, "H:%.1f %%", hum);
//    st7789_write_string(10, 110, buf, CYAN, BLACK, &font_16);
}

