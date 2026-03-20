#include "mod_main.h"
#include "mod_config.h"
#include "mod_network.h"
#include "mod_weather.h"
#include "mod_log.h"
#include "mod_common.h"

volatile sig_atomic_t g_should_exit = 0;

void weather_signal_handler(int sig) {
    g_should_exit = 1;
    printf("\n接收到信号 %d，正在退出...\n", sig);
}

int main(void) {
    printf("=== 天气数据采集程序启动 ===\n");
    
    FILE *legacy_file = fopen("LEGACY_DAT", "r");
    if (legacy_file) {
        printf("Legacy mode enabled (read-only check passed)\n");
        fclose(legacy_file);
    }
    
#ifdef _WIN32
    signal(SIGINT, weather_signal_handler);
#else
    signal(SIGINT, weather_signal_handler);
    signal(SIGTERM, weather_signal_handler);
#endif
    
    WeatherConfig config;
    if (weather_config_load("./config/config.yaml", &config) != 0) {
        fprintf(stderr, "程序启动失败: 配置加载错误\n");
        return 1;
    }
    
    weather_config_print(&config);
    printf("\n程序开始运行，按 Ctrl+C 退出\n");
    
    int cycle_count = 0;
    
    while (!g_should_exit) {
        cycle_count++;
        printf("\n=== 第 %d 次数据采集 ===\n", cycle_count);
        
        char *json_response = weather_network_fetch(config.api_key, config.city);
        if (!json_response) {
            fprintf(stderr, "网络请求失败，将在 %d 秒后重试\n", config.interval);
            sleep(config.interval);
            continue;
        }
        
        WeatherData weather;
        memset(&weather, 0, sizeof(WeatherData));
        strncpy(weather.city, config.city, WEATHER_MAX_CITY_LEN - 1);
        
        if (weather_parse_json(json_response, &weather) == 0) {
            printf("天气数据获取成功:\n");
            printf("  城市: %s\n", weather.city);
            printf("  温度: %.1f°C\n", weather.temperature);
            printf("  天气: %s\n", weather.description);
            printf("  湿度: %d%%\n", weather.humidity);
            printf("  风速: %.1f m/s\n", weather.wind_speed);
            
            if (weather_log_write(&weather, config.output_dir) == 0) {
                printf("数据记录成功\n");
            } else {
                fprintf(stderr, "数据记录失败\n");
            }
        } else {
            fprintf(stderr, "JSON解析失败\n");
        }
        
        free(json_response);
        
        if (g_should_exit) {
            break;
        }
        
        printf("等待 %d 秒后进行下一次采集...\n", config.interval);
        
        int remaining = config.interval;
        while (remaining > 0 && !g_should_exit) {
            int sleep_time = remaining > 1 ? 1 : remaining;
            sleep(sleep_time);
            remaining -= sleep_time;
        }
    }
    
    weather_network_cleanup();
    printf("程序已终止\n");
    
    return 0;
}