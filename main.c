#include <stdio.h>
#include <util/delay.h>

#include "uart.h"


int main() {
    uart_init();
    uint8_t count = 0;
    while (1) {
        printf("count = %u\r\n" ,count);
        _delay_ms(5000);
        count++;
    }
}
