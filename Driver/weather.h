#ifndef __WEAHTER_H__
#define __WEAHTER_H__

#include <stdbool.h>
#include <stdint.h>

typedef struct
{
	char city[32];
	char loaction[128];
	char weather[16];
	int weather_code;//在心知天气里有明确的描述定义，每个不同的天气返回的code值不同，
	float temperature;
} weather_info_t;

bool parse_seniverse_response(const char *response, weather_info_t *info);

#endif /* __WEAHTER_H__ */
