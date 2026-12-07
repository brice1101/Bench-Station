#include "time_util.h"

bool time_elapsed(uint32_t now, uint32_t start, uint32_t interval) {
    return (uint32_t) now - start >= interval;
}