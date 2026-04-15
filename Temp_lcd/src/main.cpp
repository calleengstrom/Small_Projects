#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>
#include <avr/interrupt.h>
#include "../include/lcd.hpp"
#include "../include/millis.hpp"
#include "../include/uart.hpp"


uint8_t dht11_read(uint8_t *temp, uint8_t *hum);
int main(void){
    
    sei();
    millis_init();
    uart_init();
    HD44780 lcd;

    uint8_t temp = 0;
    uint8_t hum = 0;
    millis_t start_temp_sesnor = millis_get();
    lcd.Clear();      
    lcd.WriteText((char *)"Starting ...");
    
    if (dht11_read(&temp, &hum))
            {
                lcd.Clear();
                char stemp[16];
                snprintf(stemp, sizeof(stemp), "Temp : %d", temp);
                
                char shum[16];
                snprintf(shum, sizeof(shum), "Humidity : %d", hum);
                
                lcd.WriteText((char *)stemp);
                lcd.GoTo(0,1);
                lcd.WriteText((char *)shum);
            }
            else
            {
                uart_print_str("DHT11 Error \r\n");
            }
   
    while(1){
         millis_t now_temp_sesnor = millis_get();
        if ((millis_t)(now_temp_sesnor - start_temp_sesnor) >= 30000)
        {
            start_temp_sesnor = now_temp_sesnor;
            if (dht11_read(&temp, &hum))
            {
                lcd.Clear();
                char stemp[16];
                snprintf(stemp, sizeof(stemp), "Temp : %d", temp);
                
                char shum[16];
                snprintf(shum, sizeof(shum), "Humidity : %d", hum);
                
                lcd.WriteText((char *)stemp);
                lcd.GoTo(0,1);
                lcd.WriteText((char *)shum);
            }
            else
            {
                uart_print_str("DHT11 Error \r\n");
            }
        }

    }
    return 0;
}