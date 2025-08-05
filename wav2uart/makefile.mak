CC      := gcc
CFLAGS  := -Wall -Wextra -std=c99 -Iinclude
LDFLAGS := -lm
SRC     := $(wildcard src/*.c)
OBJ     := $(SRC:src/%.c=build/%.o)
TARGET  := bin/wav2uart

.PHONY: all clean test flash

all: $(TARGET)

$(TARGET): $(OBJ) | bin
	$(CC) $(OBJ) -o $@ $(LDFLAGS)

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -c $< -o $@

build bin:
	mkdir -p $@

test: $(TARGET)
	$(CC) $(CFLAGS) tests/test_wav.c src/wav.c -o build/test_wav && ./build/test_wav
	$(CC) $(CFLAGS) tests/test_uart.c src/uart.c -o build/test_uart && ./build/test_uart

flash:
	arduino-cli compile --fqbn arduino:avr:uno firmware
	arduino-cli upload --fqbn arduino:avr:uno --port /dev/ttyUSB0

clean:
	rm -rf build bin