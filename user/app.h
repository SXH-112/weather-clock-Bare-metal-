#ifndef __APP_H__
#define __APP_H__

#define WIFI_SSID "suuuu"
#define WIFI_PASSWD "SXHdear521"
#define WEATHER_URL "https://api.seniverse.com/v3/weather/now.json?key=S7xRxmNL_mc-fNNCv&location=dongguan&language=en&unit=c"

void wireless_Init(void);
void wirless_initwait_connect(void);
void main_loop_Init(void);
void  main_loop(void);

#endif
