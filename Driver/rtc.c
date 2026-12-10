#include "stm32f10x.h"                  // Device header
#include <time.h>  
#include "rtc.h"  

extern uint16_t ArrayWrite[10];
extern uint16_t ArrayRead[10];

void RTC_WriteTime(void)
{
	time_t time_cnt;
	struct tm time_data;
	time_data.tm_year=ArrayWrite[0]-1900;
	time_data.tm_mon=ArrayWrite[1]-1;
	time_data.tm_mday=ArrayWrite[2];
	time_data.tm_hour=ArrayWrite[3];
	time_data.tm_min=ArrayWrite[4];
	time_data.tm_sec=ArrayWrite[5];
	time_data.tm_wday=ArrayWrite[6];
	
	time_cnt=mktime(&time_data)-8*60*60;
	
	RTC_SetCounter(time_cnt);
	RTC_WaitForLastTask();
}

void RTC_ReadTime(struct tm *time_data)
{
	time_t time_cnt;
	struct tm *p_tm;
	time_cnt=RTC_GetCounter()+8*60*60;
	
	p_tm = localtime(&time_cnt);
	
	memcpy(time_data, p_tm, sizeof(struct tm));
	
	ArrayRead[0]=time_data->tm_year+1900;
	ArrayRead[1]=time_data->tm_mon+1;
	ArrayRead[2]=time_data->tm_mday;
	ArrayRead[3]=time_data->tm_hour;
	ArrayRead[4]=time_data->tm_min;
	ArrayRead[5]=time_data->tm_sec;
	ArrayRead[6]=time_data->tm_wday;
	
}

void RTC_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR,ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_BKP,ENABLE);
	
	PWR_BackupAccessCmd(ENABLE);
	if(BKP_ReadBackupRegister(BKP_DR1)!=0xA5A5)
	{
	RCC_LSEConfig(RCC_LSE_ON);
	while(RCC_GetFlagStatus(RCC_FLAG_LSERDY)!=SET)
	{
		uint32_t Timeout=10000;
		Timeout--;
		if(Timeout==0)
		{
			break;
		}
	}
	
	RCC_RTCCLKConfig(RCC_RTCCLKSource_LSE);
	RCC_RTCCLKCmd(ENABLE);
	
	RTC_WaitForSynchro();
	RTC_WaitForLastTask();
	
	RTC_SetPrescaler(32768-1);
	RTC_WaitForLastTask();
	
	RTC_WriteTime();
	BKP_WriteBackupRegister(BKP_DR1,0xA5A5);
}
else
{
	RTC_WaitForSynchro();
	RTC_WaitForLastTask();
}
}

