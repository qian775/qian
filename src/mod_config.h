#ifndef MOD_CONFIG_H
#define MOD_CONFIG_H

#include "mod_common.h"

int weather_config_load(const char *config_path, WeatherConfig *config);
void weather_config_print(const WeatherConfig *config);

#endif