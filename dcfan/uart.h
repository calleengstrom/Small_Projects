#ifndef UART_H
#define UART_H
#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/power.h>
#include <util/atomic.h>

void uart_init(void);
void uart_tx_byte(uint8_t b);
void uart_print_str(const char *s);
void uart_print_u16(uint16_t v);
uint8_t uart_rx_available(void);
char uart_rx_byte(void);
void uart_print_trigger(uint16_t value);
void uart_print_trigger(uint16_t value);
void uart_print_timer(uint16_t timer);

#endif