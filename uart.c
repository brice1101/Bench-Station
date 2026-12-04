#include <avr/io.h>
#include "uart.h"

#define LED PB7

void uart_init(void) {
    UBRR0L = 16;  // Set BAUD divider to 16
    UCSR0A = (1 << U2X0);  // Turn on double speed
    UCSR0B = (1 << TXEN0);  // Enable the transmitter
}

void uart_putc(char c) {
    while (!(UCSR0A & (1 << UDRE0))) {}
    UDR0 = c;
}

void uart_puts(const char *s) {
    for (int i = 0; s[i] != '\0'; i++) {
        uart_putc(s[i]);
    }
}