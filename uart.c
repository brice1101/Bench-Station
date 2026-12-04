#include <avr/io.h>
#include <stdio.h>
#include "uart.h"

void uart_putc(char c) {
    while (!(UCSR0A & (1 << UDRE0))) {}
    UDR0 = c;
}

static int uart_stream_putc(char c, FILE *stream) {
    (void)stream;
    uart_putc(c);
    return 0;
}

static FILE mystdout = FDEV_SETUP_STREAM(uart_stream_putc, NULL, _FDEV_SETUP_WRITE);

void uart_init(void) {
    UBRR0L = 16;  // Set BAUD divider to 16
    UCSR0A = (1 << U2X0);  // Turn on double speed
    UCSR0B = (1 << TXEN0);  // Enable the transmitter
    stdout = &mystdout;  // Set stdout
}

void uart_puts(const char *s) {
    for (int i = 0; s[i] != '\0'; i++) {
        uart_putc(s[i]);
    }
}