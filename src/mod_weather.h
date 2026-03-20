#ifndef MOD_WEATHER_H
#define MOD_WEATHER_H

#include "mod_common.h"

int weather_parse_json(const char *json_str, WeatherData *weather);

#endif