#ifndef TIME_UTIL_H
#define TIME_UTIL_H

#include <stdint.h>
#include <stdbool.h>

// Returns true when at least interval ms have passed since start
// Safe across counter wrap, as long as real time since start is less than about 49.7 days
// Zero interval always returns true
bool time_elapsed(uint32_t now, uint32_t start, uint32_t interval);

#endif