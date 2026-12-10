#include "stm32f10x.h" 
#include <stdio.h>// Device header
#include "OLED.h"
#include "usart.h"
#include "st7789.h"
#include "font.h"
#include "aht20.h"
#include "esp_at.h"
#include "page.h"
#include "app.h"
#include "rtc.h"
#include "cpu_tick.h"
#include "W25Q64.h" 

uint16_t ArrayWrite[10];
uint16_t ArrayRead[10];

extern volatile uint32_t systick_irq_cnt;
int  main(void)
{
//	static uint32_t last_cnt=0;
	//1、有tick计时初始化，暂时没有用这个，留个位置  2、给涉及到的初始化时钟代码封装起来，放到一个board.c文件里，里面也放了printf的重定向
	cpu_tick_init();
	W25Q64_Init();
	usart_init();
	st7789_init();
	aht20_init();
	RTC_Init();
	
	
	//实际会叫中断terminal或者应用console，后续再修改//设备的初始化也会被封装进一个board.c里的board_init函数里
	printf("[SYS] Build Date: %s %s\r\n",__DATE__,__TIME__);//编译器内置的两个符号，会替换成当前的日期和时间
	//Rebuild all target files这样才能让每次出来的时间是正确的 
	WelcomePage_display();
	wireless_Init();
	WifiPage_display();
	wirless_initwait_connect();
	
	main_loop_Init();
	mainPage_display();
	
	
	
	while(1)
	{
		main_loop();
	}
}	
