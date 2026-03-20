#ifndef MOD_LOG_H
#define MOD_LOG_H

#include "mod_common.h"

int weather_log_write(const WeatherData *weather, const char *output_dir);

#endif