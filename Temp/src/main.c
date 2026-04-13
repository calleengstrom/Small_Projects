#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/power.h>
#include <util/atomic.h>

#include "../include/millis.h"
#include "../include/uart.h"
#include "../include/adc.h"

uint8_t dht11_read(uint8_t *temp, uint8_t *hum);
#define FAN_PIN PD3
int main(void)
{
    millis_init();
    uart_init();
    adc_init();

    millis_t start_temp_sesnor = millis_get();
    millis_t start_fan = millis_get();

    sei();
    millis_t x = millis_get();
    

    uint8_t temp = 0;
    uint8_t hum = 0;
    DDRD |= (1 << FAN_PIN);

    void dht11_init_millis();
    while (x < 30000)
    {
        x = millis_get();

        
        millis_t now_temp_sesnor = millis_get();
        // if ((millis_t)(now_temp_sesnor - start_temp_sesnor) >= 2000)
        // {
        //     start_temp_sesnor = now_temp_sesnor;
        //     if (dht11_read(&temp, &hum))
        //     {
        //         uart_print_str("\r\nTemp : ");
        //         uart_print_u16(temp);

        //         uart_print_str("\r\nHumidity : ");
        //         uart_print_u16(hum);

        //         uart_print_str("\r\n");
        //     }
        //     else
        //     {
        //         uart_print_str("DHT11 Error \r\n");
        //     }
        // }

        millis_t now_fan = millis_get();

        if ((millis_t)(now_fan - start_fan) >= 5000)
        {
            PORTD ^= (1<<FAN_PIN);
            start_fan = now_fan;
        }
        
        


        
    }
}