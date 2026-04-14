![284d9b0b-3516-41b8-89e6-44b1ce8b03ac](https://github.com/user-attachments/assets/83adf146-7ef2-42e1-a757-c4598a80e905)
🌡️📟 AVR LCD Temperature Display
Small AVR project for an ATmega328P that reads temperature and humidity from a DHT11 sensor and displays the values on a 16x2 HD44780 LCD.

⚙️ What It Does

Initializes millisecond timer, UART, and LCD<br>
Displays "Starting..." on boot<br>
Reads DHT11 approximately every 2.5 seconds<br>
Shows temperature on LCD row 1<br>
Shows humidity on LCD row 2<br>
Reports sensor read errors over UART

🔧 Hardware

ATmega328P @ 16 MHz<br>
HD44780 compatible 16x2 LCD (4-bit mode)<br>
DHT11 temperature & humidity sensor<br>
Potentiometer for LCD contrast<br>
USB-to-serial / Arduino-style programmer

🔌 Pin Mapping

LCD (PORTD)<br>
RS -> PD2<br>
E -> PD3<br>
D4 -> PD4<br>
D5 -> PD5<br>
D6 -> PD6<br>
D7 -> PD7

DHT11<br>
DATA -> PB0

UART (9600 8N1)<br>
TX -> PD1<br>
RX -> PD0

🛠️ Build Requirements

AVR toolchain (avr-g++, avrdude, etc.)<br>
Arduino / ATmega328P<br>
LCD 1602 module<br>
DHT11 sensor

Expected toolchain path:<br>
C:\avr\bin\avr-g++<br>
C:\avr\bin\avr-objcopy<br>
C:\avr\bin\avr-size<br>
C:\avr\bin\avrdude

🚀 Build
make<br>
make build/avrdemo.hex

📁 Project Layout

include/<br>
  lcd.hpp<br>
  dht11.hpp<br>
  millis.hpp<br>
  uart.hpp

src/<br>
  main.cpp<br>
  lcd.cpp<br>
  dht11.cpp<br>
  millis.cpp<br>
  uart.cpp

🧠 Notes

Designed for a 16x2 LCD<br>
Only integer values from DHT11 are displayed<br>
Uses simple busy-wait timing for DHT11<br>
Errors are only reported via UART
