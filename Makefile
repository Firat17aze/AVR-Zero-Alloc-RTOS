MCU = atmega328p
F_CPU = 16000000UL
CC = avr-gcc
CFLAGS = -Wall -Os -mmcu=$(MCU) -DF_CPU=$(F_CPU)
OBJCOPY = avr-objcopy
OBJDUMP = avr-objdump
SIZE = avr-size
AVRDUDE = avrdude
PROGRAMMER = arduino
PORT = COM3
BAUD = 115200

TARGET = scheduler
SRCS = main.c scheduler.c uart.c
OBJS = $(SRCS:.c=.o)
HEX = $(TARGET).hex
ELF = $(TARGET).elf

all: $(HEX)

$(ELF): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ -lm
	$(SIZE) $@

$(HEX): $(ELF)
	$(OBJCOPY) -O ihex -R .eeprom $< $@

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

upload: $(HEX)
	$(AVRDUDE) -C /etc/avrdude.conf -p $(MCU) -c $(PROGRAMMER) -P $(PORT) -b $(BAUD) -U flash:w:$(HEX):i

clean:
	rm -f $(OBJS) $(ELF) $(HEX)

.PHONY: all upload clean
