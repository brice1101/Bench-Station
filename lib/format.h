#ifndef FORMAT_H
#define FORMAT_H

#include <stddef.h>
#include <stdint.h>

// Formats milliseconds into HH:mm:ss.mmm. At most n bytes, always \0 terminated
void format_uptime(uint32_t t, char *out, size_t n);

#endif //FORMAT_H
