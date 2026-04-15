CC=C:\avr\bin\avr-g++
OBJCOPY=C:\avr\bin\avr-objcopy
AVRSIZE=C:\avr\bin\avr-size
AVRDUDE=C:\avr\bin\avrdude

MCU=atmega328p
F_CPU=16000000UL

CFLAGS=-Wall -Wextra -Wundef -pedantic \
	-Os -DF_CPU=$(F_CPU) -mmcu=$(MCU)

PORT=\\\\.\\COM3

OUTPUTDIR=build
BIN=avrdemo

SOURCES = $(wildcard src/*.cpp)
OBJS = $(addprefix $(OUTPUTDIR)/,$(notdir $(SOURCES:.cpp=.o)))

ELF=$(OUTPUTDIR)/$(BIN).elf
HEX=$(OUTPUTDIR)/$(BIN).hex

# ---------------- DEFAULT ----------------
all: $(OUTPUTDIR) $(OBJS)

$(OUTPUTDIR):
	@mkdir "$(OUTPUTDIR)"

# ---------------- COMPILE ----------------
$(OUTPUTDIR)/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -c $< -o $@

# ---------------- LINK ----------------
$(ELF): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

# ---------------- HEX ----------------
$(HEX): $(ELF)
	$(OBJCOPY) -O ihex -R .eeprom $< $@

# ---------------- FLASH ----------------
flash: $(HEX)
	$(AVRDUDE) -F -V -c arduino -p $(MCU) -P $(PORT) -U flash:w:$<:i
# -------- clean --------
clean:
	rm -rf build/

.PHONY: all clean