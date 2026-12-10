#ifndef __ESP_AT_H__
#define __ESP_AT_H__

#include <stdbool.h>
#include <stdint.h>
#include <time.h>

#define RING_BUF_LEN 256
typedef struct
{
    uint8_t buf[RING_BUF_LEN];
    uint16_t wr;
    uint16_t rd;
} ring_buf_t;



typedef struct
{
	char ssid[64];
	char bssid[18];
	int channel;
	int rssi;
	bool connected;
} esp_wifi_info_t;

typedef struct
{
    uint16_t year;
    uint8_t month;
    uint8_t day;
    uint8_t hour;
    uint8_t minute;
    uint8_t second;
    uint8_t weekday;
} esp_date_time_t;

typedef enum
{
    AT_ACK_NONE,
    AT_ACK_OK,
    AT_ACK_ERROR,
    AT_ACK_BUSY,
    AT_ACK_READY,
} at_ack_t;

extern esp_date_time_t now_time;
extern ring_buf_t usart2_rb;

bool ring_put(ring_buf_t *rb, uint8_t ch);
bool ring_get(ring_buf_t *rb, uint8_t *ch);
bool esp_at_init(void);
bool esp_at_wait_ready(uint32_t timeout);
bool esp_at_write_command(const char *command, uint32_t timeout);
const char *esp_at_get_response(void);
bool esp_at_wifi_init(void);
bool esp_at_connect_wifi(const char *ssid, const char *pwd, const char *mac);
bool esp_at_get_wifi_info(esp_wifi_info_t *info);
bool wifi_is_connected(void);
bool esp_at_sntp_init(void);
bool esp_at_sntp_get_time(struct tm *time_data);
const char *esp_at_http_get(const char *url);
void esp_at_usart_init(void);
static bool esp_at_wait_boot(uint32_t timeout);

#endif /* __ESP_AT_H__ */
