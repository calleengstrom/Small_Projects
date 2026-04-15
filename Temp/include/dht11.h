#ifndef DHT11_H
#define DHT11_H
#include <avr/io.h>
#include <util/delay.h>

static uint8_t dht11_read_byte(void);
uint8_t dht11_read(uint8_t *temp, uint8_t *hum);
void dht11_init_millis();

#endif