#include <stdio.h>
#include <avr/interrupt.h>
#include <util/delay.h>

#include "uart.h"


int main() {
    uart_init();
    sei();
    printf("Hello\r\n");
    char c;
    while (1) {
        if (uart_try_getc(&c)) {
            if (c == '\r') {
                uart_putc('\r');
                uart_putc('\n');
            } else {uart_putc(c);}
        }
    }
}
