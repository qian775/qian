#include <stdio.h>

// 简单的语法检查程序
int main(void) {
    printf("=== 语法检查测试 ===\n");
    
    // 检查基本头文件包含
    #include "src/mod_common.h"
    #include "src/mod_config.h"
    #include "src/mod_network.h"
    #include "src/mod_weather.h"
    #include "src/mod_log.h"
    #include "src/mod_main.h"
    
    printf("✓ 所有头文件包含语法正确\n");
    
    // 检查基本数据结构
    WeatherConfig config;
    WeatherData weather;
    
    printf("✓ 数据结构定义正确\n");
    
    printf("\n=== 语法检查通过 ===\n");
    printf("代码结构完整，可以尝试编译\n");
    
    return 0;
}