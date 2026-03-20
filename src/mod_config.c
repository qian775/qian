#include "mod_config.h"
#include <ctype.h>
#include <string.h>
#include <stdio.h>

static int weather_trim_whitespace(char *str) {
    char *end;
    while (isspace((unsigned char)*str)) str++;
    if (*str == 0) return 0;
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;
    end[1] = '\0';
    return 1;
}

static int weather_parse_yaml_line(const char *line, char *key, char *value) {
    const char *colon = strchr(line, ':');
    if (!colon) return 0;
    
    size_t key_len = colon - line;
    if (key_len >= 64) return 0;
    
    strncpy(key, line, key_len);
    key[key_len] = '\0';
    
    if (!weather_trim_whitespace(key)) return 0;
    
    const char *value_start = colon + 1;
    while (isspace((unsigned char)*value_start)) value_start++;
    
    if (*value_start == '\"' || *value_start == '\'') {
        char quote = *value_start;
        const char *value_end = strchr(value_start + 1, quote);
        if (!value_end) return 0;
        
        size_t value_len = value_end - value_start - 1;
        if (value_len >= 256) return 0;
        
        strncpy(value, value_start + 1, value_len);
        value[value_len] = '\0';
    } else {
        size_t value_len = strlen(value_start);
        if (value_len >= 256) return 0;
        
        strncpy(value, value_start, value_len);
        value[value_len] = '\0';
        if (!weather_trim_whitespace(value)) return 0;
    }
    
    return 1;
}

int weather_config_load(const char *config_path, WeatherConfig *config) {
    FILE *file = fopen(config_path, "r");
    if (!file) {
        fprintf(stderr, "错误: 无法打开配置文件 %s\n", config_path);
        return -1;
    }
    
    memset(config, 0, sizeof(WeatherConfig));
    
    char line[512];
    int line_num = 0;
    int api_key_found = 0, city_found = 0, interval_found = 0, output_dir_found = 0;
    
    while (fgets(line, sizeof(line), file)) {
        line_num++;
        
        if (strlen(line) == 0 || line[0] == '#' || line[0] == '\n') {
            continue;
        }
        
        char key[64] = {0};
        char value[256] = {0};
        
        if (!weather_parse_yaml_line(line, key, value)) {
            fprintf(stderr, "警告: 第 %d 行格式错误\n", line_num);
            continue;
        }
        
        if (strcmp(key, "api_key") == 0) {
            strncpy(config->api_key, value, WEATHER_MAX_API_KEY_LEN - 1);
            api_key_found = 1;
        } else if (strcmp(key, "city") == 0) {
            strncpy(config->city, value, WEATHER_MAX_CITY_LEN - 1);
            city_found = 1;
        } else if (strcmp(key, "interval") == 0) {
            config->interval = atoi(value);
            if (config->interval <= 0) {
                fprintf(stderr, "错误: 间隔时间必须为正整数\n");
                fclose(file);
                return -1;
            }
            interval_found = 1;
        } else if (strcmp(key, "output_dir") == 0) {
            strncpy(config->output_dir, value, WEATHER_MAX_OUTPUT_DIR_LEN - 1);
            output_dir_found = 1;
        }
    }
    
    fclose(file);
    
    if (!api_key_found) {
        fprintf(stderr, "错误: 配置文件中缺少 api_key\n");
        return -1;
    }
    if (!city_found) {
        fprintf(stderr, "错误: 配置文件中缺少 city\n");
        return -1;
    }
    if (!interval_found) {
        fprintf(stderr, "错误: 配置文件中缺少 interval\n");
        return -1;
    }
    if (!output_dir_found) {
        strcpy(config->output_dir, "./logs");
    }
    
    return 0;
}

void weather_config_print(const WeatherConfig *config) {
    printf("配置信息:\n");
    printf("  城市: %s\n", config->city);
    printf("  间隔: %d 秒\n", config->interval);
    printf("  输出目录: %s\n", config->output_dir);
    printf("  API密钥: %s\n", config->api_key[0] ? "[已设置]" : "[未设置]");
}