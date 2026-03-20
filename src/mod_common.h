#ifndef MOD_COMMON_H
#define MOD_COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#include <signal.h>
#define sleep(seconds) Sleep((seconds) * 1000)
#else
#include <unistd.h>
#include <signal.h>
#endif

#define WEATHER_MAX_CITY_LEN 64
#define WEATHER_MAX_API_KEY_LEN 128
#define WEATHER_MAX_OUTPUT_DIR_LEN 256
#define WEATHER_MAX_JSON_LEN 4096

typedef struct {
    char api_key[WEATHER_MAX_API_KEY_LEN];
    char city[WEATHER_MAX_CITY_LEN];
    int interval;
    char output_dir[WEATHER_MAX_OUTPUT_DIR_LEN];
} WeatherConfig;

typedef struct {
    char city[WEATHER_MAX_CITY_LEN];
    float temperature;
    char description[64];
    int humidity;
    float wind_speed;
    time_t timestamp;
} WeatherData;

extern volatile sig_atomic_t g_should_exit;

#endif