![284d9b0b-3516-41b8-89e6-44b1ce8b03ac](https://github.com/user-attachments/assets/83adf146-7ef2-42e1-a757-c4598a80e905)

# AVR LCD Temperature Display

Small AVR project for an `ATmega328P` that reads temperature and humidity from a `DHT11` sensor and shows the values on a `16x2 HD44780` LCD. 

## What It Does

- Initializes a millisecond timer, UART, and the LCD
- Shows `Starting ...` on boot
- Reads the DHT11 roughly every `2.5` seconds
- Displays temperature on LCD row 1
- Displays humidity on LCD row 2
- Reports sensor read failures over serial

## Hardware

- `ATmega328P` running at `16 MHz`
- `HD44780` compatible `16x2` LCD in 4-bit mode
- `DHT11` temperature/humidity sensor
- USB-to-serial / Arduino-style programmer for flashing

## Pin Mapping

### LCD

The LCD is connected to `PORTD`.

- `RS` -> `PD2`
- `E` -> `PD3`
- `D4` -> `PD4`
- `D5` -> `PD5`
- `D6` -> `PD6`
- `D7` -> `PD7`

### DHT11

- `DATA` -> `PB0`

### UART

The code enables the AVR hardware UART at `9600 8N1`.

- `TX` -> `PD1`
- `RX` -> `PD0`

## Build Requirements

`Arduino ATmega328P`
`HD44780` LCD 1602 module
`DHT11` Temperature/humidity sensor


This project expects the AVR toolchain to exist at:

```text
C:\avr\bin\avr-g++
C:\avr\bin\avr-objcopy
C:\avr\bin\avr-size
C:\avr\bin\avrdude
```

The `Makefile` is currently configured for:

- MCU: `atmega328p`
- Clock: `16000000UL`
- Flash port: `\\.\COM3`
- Output files: `build/avrdemo.elf` and `build/avrdemo.hex`

## Build

Compile the object files:

```powershell
make
```

Build the final firmware image:

```powershell
make build/avrdemo.hex
```


## Project Layout

```text
include/
  lcd.hpp      LCD driver interface and pin definitions
  dht11.hpp    DHT11 sensor interface
  millis.hpp   Millisecond timer API
  uart.hpp     UART interface

src/
  main.cpp     Main application loop
  lcd.cpp      HD44780 LCD driver
  dht11.cpp    DHT11 read routine
  millis.cpp   Timer-based millisecond counter
  uart.cpp     Serial debug output
```

## Runtime Notes

- The LCD driver assumes a `16x2` display.
- The program only displays the integer parts returned by the DHT11.
- DHT11 reads are implemented with simple busy-wait logic and minimal timeout handling.
- On failed checksum or bad sensor response, only the UART error message is produced.

## License

No license file is included in this repository at the moment.
