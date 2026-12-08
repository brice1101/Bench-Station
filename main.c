#include <stdio.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <string.h>

#include "uart.h"
#include "hal_timer.h"
#include "time_util.h"
#include "format.h"

#define LINE_MAX 32

static void print_uptime(void) {
    char buf[16];
    format_uptime(hal_millis(), buf, sizeof buf);
    printf("%s\r\n", buf);
}


static void handle_line(const char* line) {
    if (strcmp(line, "uptime") == 0) {
        print_uptime();
    } else if (line[0] != '\0') {
        printf("Unknown command: %s\r\n", line);
    }
}

int main(void) {
    uart_init();
    hal_tick_init();
    sei();

    printf("Hello\r\n");

    char c;
    uint32_t last_toggle = 0;
    char line[LINE_MAX];
    uint8_t len = 0;


    DDRB |= (1 << PB7);

    while (1) {
        if (uart_try_getc(&c)) {
            if (c == '\r') {  // If enter is pressed
                uart_putc('\r');
                uart_putc('\n');
                line[len] = '\0';
                handle_line(line);
                len = 0;
            } else if (c == '\b' || c == 0x7F) {  // If backspace is pressed
                if (len > 0) {  // If there is at least one character
                    len--;
                    uart_puts("\b \b");  // Terminal can't delete: move cursor back, replace with a space
                }
            } else if (len < LINE_MAX - 1) {  // One space is saved for \0
                line[len] = c;
                len++;
                uart_putc(c);
            }
        }
        if (time_elapsed(hal_millis(), last_toggle, 1000)) {
            last_toggle += 1000;
            PORTB ^= (1 << PB7);
        }
    }
}
