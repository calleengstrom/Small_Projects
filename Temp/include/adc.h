#ifndef ADC_H
#define ADC_H
#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/power.h>
#include <util/atomic.h>

void adc_init(void);
uint16_t adc_read_adc0(void);
uint16_t adc_read(uint8_t ch);
uint16_t timerFuc(uint16_t adc);
#endif