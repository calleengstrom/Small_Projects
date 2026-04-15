/* ---------- ADC ---------- */
#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/power.h>
#include <util/atomic.h>

void adc_init(void)
{
    // ADMUX:
    // REFS0=1 => AVcc som referens (Arduino Uno: 5V)
    // MUX[3:0]=0000 => ADC0 (A0)
    ADMUX = (1 << REFS0);

    // ADCSRA:
    // ADEN=1 => enable ADCF
    // Prescaler 128 => 16MHz/128 = 125kHz (bra för ADC)
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);

    // (Valfritt) stäng av digital input på ADC0 för mindre brus
    DIDR0 = (1 << ADC0D);
}


uint16_t timerFuc(uint16_t adc)
{
    return 250 + ((adc / 4) * 10);
}

/* Byt ADC-kanal */
static inline void adc_select_channel(uint8_t ch)
{
    // Behåll referens (REFS0), nollställ MUX, sätt ny kanal
    ADMUX = (ADMUX & 0xF0) | (ch & 0x0F);
}

/* Läs vald ADC-kanal */
uint16_t adc_read(uint8_t ch)
{
    adc_select_channel(ch);
    
    ADCSRA |= (1 << ADSC);              // start conversion
    while (ADCSRA & (1 << ADSC));       // wait
    
    return ADC;
}



// uint16_t adc_read_adc0(void)
// {
//     // Välj kanal ADC0 (MUX=0) men behåll REFS-bitar
//     ADMUX = (ADMUX & 0xF0) | 0x00;

//     // Starta konvertering
//     ADCSRA |= (1 << ADSC);

//     // Vänta tills klar
//     while (ADCSRA & (1 << ADSC))
//     {
//     }

//     // Läs resultat (ADCL måste läsas före ADCH när man läser 10-bitars)
//     uint8_t low = ADCL;
//     uint8_t high = ADCH;

//     return (uint16_t)(low | ((uint16_t)high << 8));
// }