CC = gcc
CFLAGS = -Wall -Wextra -Iinclude

TARGET = cache_app
SRC = src/main.c src/cache.c

all: $(TARGET)

$(TARGET): $(SRC) include/cache.h
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean
