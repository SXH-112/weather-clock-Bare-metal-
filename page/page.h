#ifndef __PAGE_H__
#define __PAGE_H__

#include <time.h>

void WelcomePage_display(void);
void err_page_dispaly(const char*msg);
void WifiPage_display(void);
void mainPage_display(void);
void main_page_redraw_outdoor_weather(const int code);
void main_page_redraw_outdoor_temprature(const float tem);
void main_page_redraw_outdoor_city(const char*city);
void main_page_redraw_wifi_ssid(const char*ssid);
void main_page_redraw_inner_temprature(const float tem);
void main_page_redraw_inner_humidity(const float hum);
void main_page_redraw_time(struct tm *time_data);
void main_page_redraw_data(struct tm *time_data);
void main_page_redraw_weekday(struct tm *time_data);
void WelcomePage_display1(void);

#endif
