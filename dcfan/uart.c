/* ---------- uart.c ---------- */
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/atomic.h>

#define F_CPU 16000000UL
#define BAUD 9600UL
#define UBRR_VALUE ((F_CPU / (16UL * BAUD)) - 1UL)

/* ---------- RX buffer ---------- */
#define UART_RX_BUF_SIZE 32

static volatile char uart_rx_buf[UART_RX_BUF_SIZE];
static volatile uint8_t uart_rx_head = 0;
static volatile uint8_t uart_rx_tail = 0;

/* ---------- INIT ---------- */
void uart_init(void)
{
    UBRR0H = (uint8_t)(UBRR_VALUE >> 8);
    UBRR0L = (uint8_t)(UBRR_VALUE & 0xFF);

    // 8N1
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);

    // Enable RX, TX + RX interrupt
    UCSR0B = (1 << RXEN0) | (1 << TXEN0) | (1 << RXCIE0);
}

/* ---------- TX ---------- */
void uart_tx_byte(uint8_t b)
{
    while (!(UCSR0A & (1 << UDRE0)))
    {
    }
    UDR0 = b;
}

void uart_print_str(const char *s)
{
    while (*s)
    {
        uart_tx_byte((uint8_t)*s++);
    }
}

void uart_print_u16(uint16_t v)
{
    char buf[6];
    uint8_t i = 0;

    if (v == 0)
    {
        uart_tx_byte('0');
        return;
    }

    while (v > 0 && i < sizeof(buf) - 1)
    {
        buf[i++] = (char)('0' + (v % 10));
        v /= 10;
    }

    while (i > 0)
    {
        uart_tx_byte((uint8_t)buf[--i]);
    }
}

/* ---------- RX ISR ---------- */
ISR(USART_RX_vect)
{
    char c = UDR0;
    uint8_t next = (uart_rx_head + 1) % UART_RX_BUF_SIZE;

    if (next != uart_rx_tail)
    {
        uart_rx_buf[uart_rx_head] = c;
        uart_rx_head = next;
    }
}

/* ---------- RX API ---------- */
uint8_t uart_rx_available(void)
{
    return uart_rx_head != uart_rx_tail;
}

char uart_rx_byte(void)
{
    char c = 0;

    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        if (uart_rx_head != uart_rx_tail)
        {
            c = uart_rx_buf[uart_rx_tail];
            uart_rx_tail = (uart_rx_tail + 1) % UART_RX_BUF_SIZE;
        }
    }
    return c;
}

/* ---------- EXAMPLE HELPERS ---------- */
void uart_print_trigger(uint16_t value)
{
    uart_print_str("Triggered?: ");
    uart_print_u16(value);
    uart_print_str("\r\n");
}

void uart_print_timer(uint16_t timer)
{
    uart_print_str("Timer=");
    uart_print_u16(timer);
    uart_print_str("\r\n");
}