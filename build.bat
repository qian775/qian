@echo off
echo === 天气程序编译脚本 ===
echo.

echo 注意: 此脚本需要安装以下依赖:
echo 1. MinGW-w64 或 Visual Studio 编译器
echo 2. libcurl 开发库
echo 3. cJSON 库
echo.

echo 如果使用MinGW-w64，请确保gcc在PATH中
echo 如果使用Visual Studio，请运行对应的开发者命令提示符
echo.

set SOURCES=src\mod_main.c src\mod_config.c src\mod_network.c src\mod_weather.c src\mod_log.c

if exist "gcc.exe" (
    echo 使用MinGW-w64编译...
    gcc -o weather.exe %SOURCES% -lcurl -lws2_32 -lwinmm -lm
    if %errorlevel% equ 0 (
        echo 编译成功! 可执行文件: weather.exe
    ) else (
        echo 编译失败，请检查依赖库
    )
) else if exist "cl.exe" (
    echo 使用Visual Studio编译...
    cl /Fe:weather.exe %SOURCES% /link libcurl.lib ws2_32.lib winmm.lib
    if %errorlevel% equ 0 (
        echo 编译成功! 可执行文件: weather.exe
    ) else (
        echo 编译失败，请检查依赖库
    )
) else (
    echo 错误: 未找到C编译器
    echo 请安装MinGW-w64或Visual Studio
)

echo.
echo 编译完成