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
#include "cpu_tick.h"
#include "rtc.h"
#include "weather.h"
#include <string.h>

#define MILLISCONDS(x) (x)
#define SECONDS(x) MILLISCONDS((x)*1000)
#define MINUTES(x) SECONDS((x)*60)
#define HOURS(x) MINUTES((x)*60)
#define DAYS(x) HOURS((x)*24)

#define TIME_SYNC_INTERVAL       DAYS(1)  
#define WIFI_UPDATE_INTERVAL     SECONDS(30)
#define TIME_UPDATA_INTERVAL     SECONDS(1)
#define INNER_UPDATA_INTERVAL    SECONDS(10)
#define OUTDOOR_UPDATA_INTERVAL  MINUTES(30)



static uint32_t time_sync;
static uint32_t wifi_update;
static uint32_t time_updata;
static uint32_t inner_updata;
static uint32_t outdoor_updata;


static void Periodic_callback(void)//回调服务函数
{
	if(time_sync>0)
		time_sync--;
	if(wifi_update>0)
		wifi_update--;
	if(time_updata>0)
		time_updata--;
	if(inner_updata>0)
		inner_updata--;
	if(outdoor_updata>0)
		outdoor_updata--;
	
}
	
void main_loop_Init(void)
{
	cpu_register_periodic_callback(Periodic_callback);
}

static void timesync(void)
{
	if(time_sync>0)
		return; 
	
	time_sync=TIME_SYNC_INTERVAL;
		
	 struct tm time_data={0};
	 if(!esp_at_sntp_get_time(&time_data))
	 {
		 printf("[SNTP] get time failed\r\n");
		 time_sync=SECONDS(5);
		 return;
	 }
	 if(time_data.tm_year<2000)
	 {
		 printf("[SNTP] invalid date format\r\n");
		 time_sync=SECONDS(5);
		 return;
	 }
	 printf("[SNTP] sync time:%04d-%02d-%02d %02d:%02d:%02d (%d)\r\n",
	 time_data.tm_year,time_data.tm_mon+1,time_data.tm_mday,
	 time_data.tm_hour,time_data.tm_min,time_data.tm_sec,
	 time_data.tm_wday);
	 
	ArrayWrite[0] = time_data.tm_year;
	ArrayWrite[1] = time_data.tm_mon + 1;  
	ArrayWrite[2] = time_data.tm_mday;
	ArrayWrite[3] = time_data.tm_hour;
	ArrayWrite[4] = time_data.tm_min;
	ArrayWrite[5] = time_data.tm_sec;
	ArrayWrite[6] = time_data.tm_wday;
	
	RTC_WriteTime();  
	 
//	time_updata=10;//是为了多任务系统执行，是开发经验,为了避免异步异常
	 
}

static void wifiupdata(void)
{
	static esp_wifi_info_t last_info ={0};//不希望出现频繁渲染的情况
	
	if(wifi_update>0)
		return; 
	
	wifi_update=WIFI_UPDATE_INTERVAL;
	
	esp_wifi_info_t info={0};
	if(!esp_at_get_wifi_info(&info))
	{
		printf("[AT] wifi info get failed\r\n");
		return;
	}
	if(memcmp(&info,&last_info,sizeof(esp_wifi_info_t))==0)
	{
		return;//不用更新屏幕了
	}
	if(last_info.connected==info.connected)
	{
		return;
	}
	if(info.connected)
	{
		printf("[WIFI] connected to %s\r\n",info.ssid);
		printf("[WIFI] SSID:%s,BSSID:%s,Channel:%d,RSSI:%d\r\n",
		info.ssid,info.bssid,info.channel,info.rssi);
		main_page_redraw_wifi_ssid(info.ssid);
	}
	else 
	{
		printf("[WIFI] disonnected from %s\r\n",last_info.ssid);
		main_page_redraw_wifi_ssid("wifi lost\r\n");
	}
	
	memcpy(&last_info,&info,sizeof(esp_wifi_info_t));
}

static void time_update(void)
{
	static struct tm last_date={0};
	struct tm date={0};
	
	memset(&date, 0, sizeof(struct tm)); 
	if(time_updata>0)
		return; 
	
	time_updata=TIME_UPDATA_INTERVAL;
	
	
	RTC_ReadTime(&date);
	
	if(last_date.tm_hour!=date.tm_hour||last_date.tm_min!=date.tm_min||
		last_date.tm_sec!=date.tm_sec)
	{
		main_page_redraw_time(&date);
	}
	if(last_date.tm_year!=date.tm_year||last_date.tm_mon!=date.tm_mon||
		last_date.tm_mday!=date.tm_mday)
	{
		main_page_redraw_data(&date);
	}
	if(last_date.tm_wday!=date.tm_wday)
	{
		main_page_redraw_weekday(&date);
	}
	
	memcpy(&last_date,&date,sizeof(struct tm));
}

static void innerupdate(void)
   {
	static float last_tem,last_hum;
	
	if(inner_updata>0)
		return;
	
	inner_updata=INNER_UPDATA_INTERVAL;
	
	if(!aht20_start_measurement())
	{
		printf("[AHT20] start measuremnt failed\r\n");
		Aht20_Unlock();
		return;
	}
	
	if(!aht20_wait_for_measurement())
	{
		printf("[AHT20] wait for measuremnt failed\r\n");
		Aht20_Unlock();
		return;
	}
	
	float tem=0.0f,hum=0.0f;
	
	if(!aht20_read_measurement(&tem,&hum))
	{
		printf("[AHT20] read measuremnt failed\r\n");
		Aht20_Unlock();
		return;
	}
	
	if(tem==last_tem||hum==last_hum)
	{
		return;
	}
	
	last_tem=tem;
	last_hum=hum;
	printf("[AHT20] Tem:%.1f,Hum:%.1f\r\n",tem,hum);
	main_page_redraw_inner_temprature(tem);
	main_page_redraw_inner_humidity(hum);
}

static void outdoorupdate(void)
{
	static weather_info_t last_weather={0};
	
	if(outdoor_updata>0)
		return;
	
	outdoor_updata=OUTDOOR_UPDATA_INTERVAL;
	
	weather_info_t weather={0};
	const char *weather_url=WEATHER_URL;
	const char *weather_http_response=esp_at_http_get(weather_url);
	if(weather_http_response==NULL)
	{
		printf("[weather] http error\r\n");
		return;
	}
	if(!parse_seniverse_response(weather_http_response,&weather))
	{
		printf("[weather] prase failed\r\n");
		return;
	}
	
	if(memcmp(&last_weather,&weather,sizeof(weather_info_t))==0)
	{
		return;
	}
	
	memcpy(&last_weather,&weather,sizeof(weather_info_t));
	
	printf("[weather] %s,%s,%.1f\r\n",weather.city,weather.weather,weather.temperature);
	
	main_page_redraw_outdoor_temprature(weather.temperature);
	main_page_redraw_outdoor_weather(weather.weather_code);
}

void  main_loop(void)
{
	timesync();
	time_update();
	wifiupdata();
	innerupdate(); 
	outdoorupdate();
}                                                                    

//esp_date_time_t now_time;
//// 状态枚举，方便管理
//typedef enum
//{
//    ESP_STATE_INIT,
//    ESP_STATE_CONNECT_WIFI,
//    ESP_STATE_WAIT_SNTP,
//    ESP_STATE_RUN,
//} esp_state_t;

//int main(void)
//{
//    esp_state_t state = ESP_STATE_INIT;
//    uint32_t wait_tick = 0;
//	float aht20_temp, aht20_hum;
//	 bool aht_ok = false;
//    bool time_ok = false;
//	
//    usart_init();
//    st7789_init();
//    aht20_init();
//	

//     while(1)
//    {
//        // AHT20读取
//        aht_ok = false;
//        if(aht20_start_measurement())
//        {
//            if(aht20_wait_for_measurement())
//            {
//                if(aht20_read_measurement(&aht20_temp, &aht20_hum))
//                {
//                    aht_ok = true;
//                    printf("Temp:%.2f C  Hum:%.2f %%\r\n", aht20_temp, aht20_hum);
//                }
//            }
//        }
//        if(!aht_ok)
//        {
//            printf("AHT20 read error!\r\n");
//            aht20_temp = 0;
//            aht20_hum = 0;
//        }

//        // 获取网络时间
//        time_ok = false;
//        if(esp_at_write_command("AT+CIPSNTPTIME?\r\n", 2000) == AT_ACK_OK)
//        {
//            if(esp_at_sntp_get_time(&now_time))
//            {
//                time_ok = true;
//                printf("Time: %04d-%02d-%02d %02d:%02d:%02d Week:%d\r\n",
//                    now_time.year, now_time.month, now_time.day,
//                    now_time.hour, now_time.minute, now_time.second,
//                    now_time.weekday);
//            }
//        }
//        else
//        {
//            printf("Get SNTP time fail\r\n");
//        }

//        // 屏幕刷新
//        if(time_ok)
//        {
//            st7789_show_clock(&now_time, aht20_temp, aht20_hum);
//        }
//        else
//        {
//            st7789_write_string(10,40,"Time Get Fail",RED,BLACK,&font_16);
//        }

//        Delay_ms(1000);
//    }
//}
		
//        switch(state)
//        {
//            case ESP_STATE_INIT:
//                if(esp_at_init())
//                {
//                    printf("ESP init OK\r\n");
//                    state = ESP_STATE_CONNECT_WIFI;
//                }
//                else
//                {
//                    printf("ESP init FAIL\r\n");
//                    Delay_ms(800);
//                }
//                break;

//            case ESP_STATE_CONNECT_WIFI:
//				esp_at_wifi_init();
//                if(esp_at_connect_wifi("suuuu","SXHdear521",NULL))
//                {
//                    printf("WiFi connect OK\r\n");
//                    esp_at_sntp_init();  // 配置时区+NTP服务器
//                    wait_tick = 0;
//                    state = ESP_STATE_WAIT_SNTP;
//                }
//                else
//                {
//                    printf("WiFi connect FAIL, retry...\r\n");
//                    Delay_ms(5000);
//                }
//                break;

//            case ESP_STATE_WAIT_SNTP:
//                wait_tick++;
//                if(esp_at_sntp_get_time(&time) && time.year > 1970) // 判断不是原点时间
//                {
//                    printf("SNTP sync OK!\r\n");
//                    state = ESP_STATE_RUN;
//                }
//                else if(wait_tick > 10) // 最多等10*500ms=5s，超时重连WiFi
//                {
//                    printf("SNTP sync timeout, reconnect WiFi\r\n");
//                    state = ESP_STATE_CONNECT_WIFI;
//                }
//                Delay_ms(5000);
//                break;

//            case ESP_STATE_RUN:
//                if(esp_at_sntp_get_time(&time))
//                {
//                    printf("Time:%04d-%02d-%02d %02d:%02d:%02d week:%d\r\n",
//                           time.year,time.month,time.day,time.hour,time.minute,time.second,time.weekday);
//                    // 这里后面可以加：ST7789屏幕刷新时间、刷新AHT20温湿度
//                }
//                Delay_ms(5000);
//                break;

//            default:
//                state = ESP_STATE_INIT;
//                break;
//        }
//    }

//    {
//        if(aht20_init())
//        {
//            printf("AHT20 init OK\r\n");
//			st7789_write_string(10,10,"AHT20 Ready",GREEN,BLACK,&font_16);
//            break;
//        }
//        else
//        {
//            printf("AHT20 init FAIL! Bus recovery retry...\r\n");
//			st7789_write_string(10,10,"AHT20 Retry...",RED,BLACK,&font_16);
//            I2C2_BusRecovery();
//            Delay_ms(50);   // 给AHT20稳定时间
//        }
//    }

//    
//	
//	while(1)
//    {                                      
//        float temp, hum;
//        if(aht20_start_measurement())
//        {
//            if(aht20_wait_for_measurement())
//            {
//                if(aht20_read_measurement(&temp, &hum))
//                {
//                    printf("Temp:%.2f C  Hum:%.2f %%RH\r\n",temp,hum);
//					ST7789_ShowTempHum(temp,hum);
//                }
//                else
//                {
//					I2C2_BusRecovery();
//					Delay_ms(50);
//					aht20_init();
//                }
//            }
//            else
//            {
//				I2C2_BusRecovery();
//				Delay_ms(50);
//				aht20_init();
//            }
//        }
//        else
//        {
//			I2C2_BusRecovery();
//			Delay_ms(50);
//			aht20_init();
//        }
//        Delay_ms(5000);
//    }
//}
