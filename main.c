#include <util/delay.h>

#include "uart.h"


int main() {
    uart_init();
    while (1) {
        uart_puts("Hello\r\n");
        _delay_ms(5000);
    }
}
