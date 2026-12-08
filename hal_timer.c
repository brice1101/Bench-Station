#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/atomic.h>
#include "hal_timer.h"

static volatile uint32_t ms_ticks;

void hal_tick_init(void) {
    TCCR0A = (1 << WGM01);
    OCR0A = 249;
    TIMSK0 = (1 << OCIE0A);

    TCCR0B = (1 << CS01) | (1 << CS00);  // Assigning this starts the timer
}

ISR(TIMER0_COMPA_vect) {
    ms_ticks++;
}

uint32_t hal_millis(void) {
    uint32_t now;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {  // 32 bit value takes 4 separate byte loads. Atomic block so ISR can't fire
        now = ms_ticks;
    }
    return now;
}
