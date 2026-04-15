#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/atomic.h>
#include <stdlib.h> // atoi
#include "uart.h"

#define FAN_PIN PD3 // OC2B (Arduino pin 3)

/* ---------- PWM INIT (Timer2, Fast PWM) ---------- */
void pwm_init(void)
{
    DDRD |= (1 << FAN_PIN); // PD3 output

    // Fast PWM, TOP = 0xFF
    TCCR2A =
        (1 << WGM20) | (1 << WGM21) | // Fast PWM
        (1 << COM2B1);                // Clear OC2B on compare

    // Prescaler 64  → ca 1 kHz PWM
    TCCR2B =
        (1 << CS22); // clk/64

    OCR2B = 0; // start med fläkten av
}

/* ---------- MAIN ---------- */
int main(void)
{
    char buf[4]; // max "255"
    uint8_t idx = 0;

    uart_init();
    pwm_init();
    sei();

    uart_print_str("Enter speed 0-255:\r\n");

// while (1)
// {
//     PORTD |= (1<<FAN_PIN);
// }


    while (0)
    {
        if (uart_rx_available())
        {
            char c = uart_rx_byte();

            // ENTER avslutar talet
            if (c == '\r' || c == '\n')
            {
                buf[idx] = '\0';
                idx = 0;

                int value = atoi(buf);

                if (value >= 0 && value <= 255)
                {
                    // OCR2B = (uint8_t)value;
                    uart_print_str("PWM set to ");
                    uart_print_u16(value);
                    uart_print_str("\r\n");
                }
                else
                {
                    uart_print_str("Invalid (0-255)\r\n");
                }
            }
            // Samla siffror
            else if (c >= '0' && c <= '9' && idx < sizeof(buf) - 1)
            {
                buf[idx++] = c;
            }
        }
    }
}