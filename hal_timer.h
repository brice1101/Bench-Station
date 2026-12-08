#ifndef HAL_TIMER_H
#define HAL_TIMER_H

#include <stdint.h>

// Starts the 1ms system tick. Call once before sei().
void hal_tick_init(void);

// Milliseconds since hal_tick_init(). Wraps after about 49.7 days
uint32_t hal_millis(void);

#endif //HAL_TIMER_H
