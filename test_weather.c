#include <stdio.h>
#include <string.h>
#include "src/mod_config.h"
#include "src/mod_weather.h"
#include "src/mod_log.h"

int main(void) {
    printf("=== 天气程序功能测试 ===\n");
    
    WeatherConfig config;
    if (weather_config_load("./config/config.yaml", &config) == 0) {
        printf("✓ 配置加载测试通过\n");
        weather_config_print(&config);
    } else {
        printf("✗ 配置加载测试失败\n");
        return 1;
    }
    
    char test_json[] = "{"
        "\"name\":\"Beijing\","
        "\"main\":{\"temp\":15.5,\"humidity\":65},"
        "\"weather\":[{\"description\":\"晴\"}],"
        "\"wind\":{\"speed\":3.2},"
        "\"dt\":1700000000"
        "}";
    
    WeatherData weather;
    if (weather_parse_json(test_json, &weather) == 0) {
        printf("✓ JSON解析测试通过\n");
        printf("  解析结果: %s, %.1f°C, %s, %d%%, %.1f m/s\n",
               weather.city, weather.temperature, weather.description,
               weather.humidity, weather.wind_speed);
    } else {
        printf("✗ JSON解析测试失败\n");
        return 1;
    }
    
    if (weather_log_write(&weather, "./logs") == 0) {
        printf("✓ 日志写入测试通过\n");
    } else {
        printf("✗ 日志写入测试失败\n");
        return 1;
    }
    
    printf("\n=== 所有测试通过 ===\n");
    printf("程序可以正常编译和运行\n");
    
    return 0;
}