#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "format.h"

static void test_zero(void) {
    char buf[16];
    format_uptime(0, buf, sizeof buf);
    assert(strcmp(buf, "00:00:00.000") == 0);
}

static void test_ms_pad(void) {
    char buf[16];
    format_uptime(5, buf, sizeof buf);
    assert(strcmp(buf, "00:00:00.005") == 0);  // Test padding on ms
}

static void test_separation(void) {
    char buf[16];
    format_uptime(83456, buf, sizeof buf);
    assert(strcmp(buf, "00:01:23.456") == 0);
}

static void test_no_hour_wrap(void) {
    char buf[16];
    format_uptime(90000000, buf, sizeof buf);
    assert(strcmp(buf, "25:00:00.000") == 0);
}

static void test_limit(void) {
    char buf[16];
    format_uptime(4294967295, buf, sizeof buf);  // Largest possible value that also fits into 16 bytes
    assert(strcmp(buf, "1193:02:47.295") == 0);
}

static void test_small_buffer(void) {
    char buf[6];  // String length 5, plus \0 on the end
    format_uptime(83456, buf, sizeof buf);
    assert(strcmp(buf, "00:01") == 0);
}

int main(void) {
    test_zero();
    test_ms_pad();
    test_separation();
    test_no_hour_wrap();
    test_limit();
    test_small_buffer();
    printf("All time_util tests passed\n");
    return 0;
}
