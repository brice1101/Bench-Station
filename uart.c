#include <avr/io.h>
#include <stdio.h>
#include <avr/interrupt.h>
#include <stdbool.h>
#include "uart.h"
#include "ring_buffer.h"

static ring_buffer_t rx_buf;
static volatile uint8_t rx_overflows;

ISR(USART0_RX_vect) {
    uint8_t c = UDR0;
    bool ok = rb_put(&rx_buf, c);
    if (!ok) {
        rx_overflows++;
    }
}

void uart_putc(char c) {
    while (!(UCSR0A & (1 << UDRE0))) {}
    UDR0 = c;
}

static int uart_stream_putc(char c, FILE *stream) {
    (void)stream;
    uart_putc(c);
    return 0;
}

bool uart_try_getc(char *out) {
    uint8_t c;
    if (!rb_get(&rx_buf, &c)) {
        return false;
    }
    *out = c;
    return true;
}

static FILE mystdout = FDEV_SETUP_STREAM(uart_stream_putc, NULL, _FDEV_SETUP_WRITE);

void uart_init(void) {
    rb_init(&rx_buf);
    UBRR0L = 16;  // Set BAUD divider to 16
    UCSR0A = (1 << U2X0);  // Turn on double speed
    UCSR0B = (1 << TXEN0);  // Enable the transmitter
    UCSR0B |= (1 << RXEN0);  // Enable the receiver
    UCSR0B |= (1 << RXCIE0);  // Enables interrupt on RXC0 Flag
    stdout = &mystdout;  // Set stdout
}

void uart_puts(const char *s) {
    for (int i = 0; s[i] != '\0'; i++) {
        uart_putc(s[i]);
    }
}