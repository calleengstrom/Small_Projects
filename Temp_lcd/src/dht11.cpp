#include <avr/io.h>
#include <util/delay.h>
#include "../include/millis.hpp"
#include "../include/millis.hpp"


#define DHT11_PIN PB0
#define DHT11_PORT PORTB
#define DHT11_DDR DDRB
#define DHT11_PINREG PINB

static uint8_t dht11_read_byte(void)
{
    uint8_t i, byte = 0;

    for (i = 0; i < 8; i++)
    {
        // vänta på att signal blir HIGH
        while (!(DHT11_PINREG & (1 << DHT11_PIN)))
            ;

        _delay_us(30);

        if (DHT11_PINREG & (1 << DHT11_PIN))
        {
            byte |= (1 << (7 - i));
            while (DHT11_PINREG & (1 << DHT11_PIN))
                ;
        }
    }

    return byte;
}

uint8_t dht11_read(uint8_t *temp, uint8_t *hum)
{
    uint8_t h_int, h_dec, t_int, t_dec, checksum;

    // START SIGNAL
    DHT11_DDR |= (1 << DHT11_PIN);   // output
    DHT11_PORT &= ~(1 << DHT11_PIN); // low
    millis_t start = millis_get();

    while ((millis_t)(millis_get() - start) <= 18)
    {
    }
    start = millis_get();

    DHT11_PORT |= (1 << DHT11_PIN); // high
    _delay_us(40);

    DHT11_DDR &= ~(1 << DHT11_PIN); // input

    // väntar sensor respons (enkelt, utan timeout)
    while (DHT11_PINREG & (1 << DHT11_PIN))
        ;
    while (!(DHT11_PINREG & (1 << DHT11_PIN)))
        ;
    while (DHT11_PINREG & (1 << DHT11_PIN))
        ;

    // data
    h_int = dht11_read_byte();
    h_dec = dht11_read_byte();
    t_int = dht11_read_byte();
    t_dec = dht11_read_byte();
    checksum = dht11_read_byte();

    if ((uint8_t)(h_int + h_dec + t_int + t_dec) != checksum)
        return 0; // fel

    *hum = h_int;
    *temp = t_int;

    return 1; // ok
}