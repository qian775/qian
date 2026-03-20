#include "mod_log.h"
#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#include <direct.h>
#define mkdir(path) _mkdir(path)
#else
#include <sys/stat.h>
#endif

void weather_sanitize_filename(char *filename) {
    char *p = filename;
    while (*p) {
        if ((unsigned char)*p < 32 || *p == '<' || *p == '>' || *p == ':' || 
            *p == '"' || *p == '|' || *p == '?' || *p == '*' || *p == '/' || 
            *p == '\\') {
            *p = '_';
        }
        p++;
    }
}

int weather_log_write(const WeatherData *weather, const char *output_dir) {
    if (!weather || !output_dir) {
        fprintf(stderr, "错误: 无效的输入参数\n");
        return -1;
    }
    
#ifdef _WIN32
    DWORD attrib = GetFileAttributesA(output_dir);
    if (attrib == INVALID_FILE_ATTRIBUTES) {
        if (mkdir(output_dir) != 0) {
            fprintf(stderr, "错误: 无法创建输出目录 %s\n", output_dir);
            return -1;
        }
    }
#else
    struct stat st = {0};
    if (stat(output_dir, &st) == -1) {
        if (mkdir(output_dir, 0755) != 0) {
            fprintf(stderr, "错误: 无法创建输出目录 %s\n", output_dir);
            return -1;
        }
    }
#endif
    
    char safe_city[WEATHER_MAX_CITY_LEN];
    strncpy(safe_city, weather->city, sizeof(safe_city) - 1);
    safe_city[sizeof(safe_city) - 1] = '\0';
    weather_sanitize_filename(safe_city);
    
    char filename[512];
    snprintf(filename, sizeof(filename), "%s/weather_log_%s.txt", output_dir, safe_city);
    
    FILE *file = fopen(filename, "a");
    if (!file) {
        fprintf(stderr, "错误: 无法打开日志文件 %s\n", filename);
        return -1;
    }
    
    struct tm *timeinfo = localtime(&weather->timestamp);
    char timestamp[64];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", timeinfo);
    
    fprintf(file, "%s | %s | %.1f°C | %s | %d%% | %.1f m/s\n",
            timestamp, weather->city, weather->temperature, 
            weather->description, weather->humidity, weather->wind_speed);
    
    fclose(file);
    
    printf("天气数据已记录: %s\n", filename);
    return 0;
}