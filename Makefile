CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
LIBS = -lcurl -lm
SRCDIR = src
SOURCES = $(wildcard $(SRCDIR)/mod_*.c)
TARGET = weather

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCES) $(LIBS)

clean:
	rm -f $(TARGET)
	rm -rf logs/*.txt

install-deps:
	echo "请确保已安装以下依赖库:"
	echo "- libcurl (网络请求)"
	echo "- cJSON (JSON解析)"
	echo "在Ubuntu/Debian上可以使用: sudo apt-get install libcurl4-openssl-dev"
	echo "cJSON需要手动下载并编译: https://github.com/DaveGamble/cJSON"

.PHONY: clean install-deps