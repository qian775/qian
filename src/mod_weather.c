#include "mod_weather.h"
#include "cJSON.h"
#include <string.h>
#include <stdio.h>

int weather_parse_json(const char *json_str, WeatherData *weather) {
    if (!json_str || !weather) {
        fprintf(stderr, "错误: 无效的输入参数\n");
        return -1;
    }
    
    cJSON *root = cJSON_Parse(json_str);
    if (!root) {
        fprintf(stderr, "错误: JSON解析失败\n");
        return -1;
    }
    
    cJSON *cod = cJSON_GetObjectItem(root, "cod");
    if (cod && cod->valueint != 200) {
        cJSON *message = cJSON_GetObjectItem(root, "message");
        fprintf(stderr, "错误: API返回错误: %s\n", message ? message->valuestring : "未知错误");
        cJSON_Delete(root);
        return -1;
    }
    
    cJSON *name = cJSON_GetObjectItem(root, "name");
    if (name) {
        strncpy(weather->city, name->valuestring, WEATHER_MAX_CITY_LEN - 1);
    }
    
    cJSON *main = cJSON_GetObjectItem(root, "main");
    if (main) {
        cJSON *temp = cJSON_GetObjectItem(main, "temp");
        if (temp) {
            weather->temperature = (float)temp->valuedouble;
        }
        
        cJSON *humidity = cJSON_GetObjectItem(main, "humidity");
        if (humidity) {
            weather->humidity = humidity->valueint;
        }
    }
    
    cJSON *weather_array = cJSON_GetObjectItem(root, "weather");
    if (weather_array && cJSON_IsArray(weather_array)) {
        cJSON *first_weather = cJSON_GetArrayItem(weather_array, 0);
        if (first_weather) {
            cJSON *description = cJSON_GetObjectItem(first_weather, "description");
            if (description) {
                strncpy(weather->description, description->valuestring, sizeof(weather->description) - 1);
            }
        }
    }
    
    cJSON *wind = cJSON_GetObjectItem(root, "wind");
    if (wind) {
        cJSON *speed = cJSON_GetObjectItem(wind, "speed");
        if (speed) {
            weather->wind_speed = (float)speed->valuedouble;
        }
    }
    
    cJSON *dt = cJSON_GetObjectItem(root, "dt");
    if (dt) {
        weather->timestamp = (time_t)dt->valueint;
    } else {
        weather->timestamp = time(NULL);
    }
    
    cJSON_Delete(root);
    
    if (weather->city[0] == '\0') {
        fprintf(stderr, "警告: 未找到城市名称\n");
    }
    
    return 0;
}