#ifndef __RTC_H__
#define __RTC_H__

extern uint16_t ArrayWrite[10];
extern uint16_t ArrayRead[10];

void RTC_WriteTime(void);
void RTC_ReadTime(struct tm *time_data);
void RTC_Init(void);


#endif
