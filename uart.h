#ifndef BENCH_STATION_UART_H
#define BENCH_STATION_UART_H

#include <stdbool.h>

// Initializes the UART driver, connects printf to UART. Must be called before uart_putc and uart_puts
void uart_init(void);

// Transmits a single character to UART
void uart_putc(char c);

// Transmits a series of characters to UART. Waits until every character has been added to the hardware
void uart_puts(const char *s);

// Receives a single character from UART
bool uart_try_getc(char *out);

#endif
