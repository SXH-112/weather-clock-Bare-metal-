#include "usart.h"
#include <stdio.h>
#include "esp_at.h"
#include "page.h"
#include "app.h"

void wireless_Init(void) 
	{	if(!esp_at_init())
	{
		printf("[AT] init failed\n");
		goto err;
	}
	printf("[AT] inited\n");
	if(!esp_at_wifi_init())
	{
		printf("[WIFI] init failed\n");
		goto err;
	}
	printf("[WIFI] inited\n");
	
	if(!esp_at_sntp_init())
	{
		printf("[SNTP] init failed\n");
		goto err;
	}
	printf("[SNTP] inited\n");
	return;
	
	err:
				err_page_dispaly("WIIF EEROR");
				while(1)
					{
						;
					}	
	}

	void wirless_initwait_connect(void)
	{
		esp_at_connect_wifi(WIFI_SSID,WIFI_PASSWD,NULL);
			printf("[WIFI] connecting\n");
		
			for(uint32_t i=0;i<10*1000;i++)
			{
			cpu_delay_ms(100);
			esp_wifi_info_t wifi={0};
			if(esp_at_get_wifi_info(&wifi)&&wifi.connected)
				{
					printf("[WIFI] Connected\r\n");
					printf("[WIFI] SSID:%s,BSSSID:%s,Channel:%d,RSSI:%d\n",wifi.ssid,wifi.bssid,wifi.channel,wifi.rssi);
				return;
				}
				printf("[WIFI] Connection Timeout\n");
				err:
				err_page_dispaly("WIIF EEROR");
				while(1)
					{
						;
					}	
			}
	}
	 	