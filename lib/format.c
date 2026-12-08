#include "format.h"

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

void format_uptime(uint32_t t, char *out, size_t n) {
    uint16_t ms = t % 1000;
    t /= 1000;
    uint16_t sec = t % 60;
    t /= 60;
    uint16_t min = t % 60;
    t /= 60;
    uint32_t hr = t;
    snprintf(out, n, "%02lu:%02u:%02u.%03u", (unsigned long)hr, min, sec, ms);
}