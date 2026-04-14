#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include "./include/lcd.hpp"
#include "./include/millis.hpp"



int main(void){
    HD44780 lcd;

     // Initialize the LCD
    lcd.Clear();      // Clear the LCD

    lcd.WriteText((char *)"0123456789abcdef0123456789abcdef");
    
   
    while(1){
    }
    return 0;
}