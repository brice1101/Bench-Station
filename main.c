#include <stdio.h>
#include <avr/interrupt.h>

#include "uart.h"
#include "hal_timer.h"
#include "time_util.h"


int main() {
    uart_init();
    hal_tick_init();
    sei();
    printf("Hello\r\n");
    char c;
    uint32_t last_toggle = 0;
    DDRB |= (1 << PB7);
    while (1) {
        if (uart_try_getc(&c)) {
            if (c == '\r') {
                uart_putc('\r');
                uart_putc('\n');
            } else {uart_putc(c);}
        }
        if (time_elapsed(hal_millis(), last_toggle, 1000)) {
            last_toggle += 1000;
            PORTB ^= (1 << PB7);
        }
    }
}
