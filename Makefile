MCU		= atmega2560
F_CPU	= 16000000UL
PORT   ?= /dev/ttyACM0
TARGET	= main

SRCS = main.c uart.c lib/ring_buffer.c hal_timer.c lib/time_util.c lib/format.c
HDRS = uart.h lib/ring_buffer.h hal_timer.h lib/time_util.h lib/format.h

CC		= avr-gcc
CFLAGS	= -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -Wextra -std=c11 -Ilib

HOST_CC		= gcc
HOST_CFLAGS	= -Wall -Wextra -Werror -std=c11 -g -Ilib -fsanitize=address,undefined

all: $(TARGET).hex

$(TARGET).elf: $(SRCS) $(HDRS)
	$(CC) $(CFLAGS) $(SRCS) -o $@
	avr-size --mcu=$(MCU) -C $@

$(TARGET).hex: $(TARGET).elf
	avr-objcopy -O ihex -R .eeprom $< $@

flash: $(TARGET).hex
	avrdude -p m2560 -c wiring -P $(PORT) -b 115200 -D -U flash:w:$<:i

disasm: $(TARGET).elf
	avr-objdump -d $< | less

clean:
	rm -f *.elf *.hex

test: build/test_ring_buffer build/test_time_util build/test_format
	./build/test_ring_buffer
	./build/test_time_util
	./build/test_format

build/test_ring_buffer: test/test_ring_buffer.c lib/ring_buffer.c lib/ring_buffer.h | build
	$(HOST_CC) $(HOST_CFLAGS) -o $@ test/test_ring_buffer.c lib/ring_buffer.c

build/test_time_util: test/test_time_util.c lib/time_util.c lib/time_util.h | build
	$(HOST_CC) $(HOST_CFLAGS) -o $@ test/test_time_util.c lib/time_util.c

build/test_format: test/test_format.c lib/format.c lib/format.h | build
	$(HOST_CC) $(HOST_CFLAGS) -o $@ test/test_format.c lib/format.c

build:
	mkdir -p build

.PHONY: all flash disasm clean test