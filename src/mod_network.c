#include "mod_network.h"
#include <curl/curl.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

static size_t weather_write_callback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    char **response = (char **)userp;
    
    char *ptr = realloc(*response, realsize + 1);
    if (!ptr) {
        fprintf(stderr, "错误: 内存分配失败\n");
        return 0;
    }
    
    *response = ptr;
    memcpy(*response, contents, realsize);
    (*response)[realsize] = '\0';
    
    return realsize;
}

char* weather_network_fetch(const char *api_key, const char *city) {
    CURL *curl;
    CURLcode res;
    char *response = NULL;
    
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    
    if (!curl) {
        fprintf(stderr, "错误: 无法初始化CURL\n");
        return NULL;
    }
    
    char url[512];
    snprintf(url, sizeof(url), 
             "https://api.openweathermap.org/data/2.5/weather?q=%s&appid=%s&units=metric&lang=zh_cn",
             city, api_key);
    
    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, weather_write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "WeatherApp/1.0");
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);
    
    res = curl_easy_perform(curl);
    
    if (res != CURLE_OK) {
        fprintf(stderr, "错误: 网络请求失败: %s\n", curl_easy_strerror(res));
        if (response) free(response);
        response = NULL;
    }
    
    curl_easy_cleanup(curl);
    
    return response;
}

void weather_network_cleanup(void) {
    curl_global_cleanup();
}