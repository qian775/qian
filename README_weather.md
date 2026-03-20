# 天气数据采集程序

一个用C语言实现的多文件命令行天气数据采集工具，能够定时获取指定城市的天气信息并记录到日志文件。

## 功能特性

- ✅ 从YAML配置文件读取设置
- ✅ 使用libcurl进行HTTP网络请求
- ✅ 使用cJSON解析JSON天气数据
- ✅ 定时循环获取天气信息
- ✅ 信号处理（Ctrl+C优雅退出）
- ✅ 错误处理和资源清理
- ✅ 多文件模块化设计

## 项目结构

```
weather_app/
├── src/                    # 源代码目录
│   ├── mod_common.h       # 公共数据结构定义
│   ├── mod_config.[ch]    # 配置管理模块
│   ├── mod_network.[ch]   # 网络请求模块
│   ├── mod_weather.[ch]   # 天气数据解析模块
│   ├── mod_log.[ch]       # 日志文件模块
│   └── mod_main.[ch]      # 主程序模块
├── config/
│   └── config.yaml        # 配置文件
├── logs/                  # 日志输出目录（自动创建）
├── LEGACY_DAT            # 向后兼容标志文件
├── Makefile              # 编译配置
└── test_weather.c        # 功能测试程序
```

## 编译安装

### 依赖要求

- **libcurl**: 网络请求库
- **cJSON**: JSON解析库
- **标准C库**: 包含数学库(-lm)

### Ubuntu/Debian 安装依赖

```bash
sudo apt-get update
sudo apt-get install libcurl4-openssl-dev
# cJSON需要手动编译安装
```

### 编译程序

```bash
# 使用Makefile编译
gcc -o weather src/mod_*.c -lcurl -lm

# 或者直接使用gcc
make
```

## 配置说明

编辑 `config/config.yaml` 文件：

```yaml
api_key: "your_openweathermap_api_key"
city: "Beijing"
interval: 1800
output_dir: "./logs"
```

- **api_key**: OpenWeatherMap API密钥（需要注册获取）
- **city**: 城市名称（支持中文和英文）
- **interval**: 采集间隔（秒），默认1800秒（30分钟）
- **output_dir**: 日志输出目录

## 使用方法

### 运行程序

```bash
./weather
```

程序启动后会显示配置信息并开始定时采集天气数据。

### 输出格式

日志文件保存在 `logs/weather_log_<城市名>.txt`，格式如下：

```
2024-01-01 12:00:00 | Beijing | 15.5°C | 晴 | 65% | 3.2 m/s
2024-01-01 12:30:00 | Beijing | 16.0°C | 多云 | 60% | 2.8 m/s
```

### 停止程序

按 `Ctrl+C` 优雅退出程序，程序会清理资源并输出退出信息。

## 功能测试

编译并运行测试程序：

```bash
gcc -o test_weather test_weather.c src/mod_*.c -lcurl -lm
./test_weather
```

测试程序会验证配置加载、JSON解析和日志写入功能。

## 技术实现

### 模块设计

1. **mod_config**: 简单的YAML解析器，支持键值对配置
2. **mod_network**: libcurl封装，处理HTTP GET请求
3. **mod_weather**: cJSON解析，提取天气数据字段
4. **mod_log**: 文件I/O操作，格式化输出日志
5. **mod_main**: 主循环控制，信号处理和资源管理

### 约束条件实现

- ✅ 所有源文件位于 `src/` 目录
- ✅ 文件命名遵循 `mod_<模块名>.c/h` 格式
- ✅ 函数前缀 `weather_`，全局变量前缀 `g_`
- ✅ 使用相对路径访问文件
- ✅ YAML配置文件格式
- ✅ 纯文本日志输出
- ✅ LEGACY_DAT文件只读检查

### 错误处理

- 配置文件缺失或格式错误时程序退出
- 网络请求失败时记录错误并继续下一次尝试
- JSON解析失败时跳过当前数据采集
- 文件操作失败时输出错误信息

## 注意事项

1. **API密钥**: 需要注册OpenWeatherMap获取免费API密钥
2. **城市名称**: 支持中文城市名，但文件名会进行ASCII转义
3. **权限**: 确保程序有权限创建日志目录和文件
4. **网络**: 需要稳定的网络连接访问天气API
5. **兼容性**: 在Windows下编译可能需要调整路径分隔符

## 许可证

本项目仅用于学习和演示目的。