#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include "time_util.h"

static void test_not_yet_elapsed(void) {
    bool result = time_elapsed(100, 0, 500);
    assert(!result);
}

static void test_one_short_of_boundary(void) {
    bool result = time_elapsed(499, 0, 500);
    assert(!result);
}

static void test_boundary(void) {
    bool result = time_elapsed(500, 0, 500);  // exactly interval counts as elapsed
    assert(result);
}

static void test_past_boundary(void) {
    bool result = time_elapsed(10000, 0, 500);
    assert(result);
}

static void test_near_wrap(void) {
    bool result = time_elapsed(0xFFFFFF10, 0xFFFFFF00, 500);
    assert(!result);
}

static void test_across_wrap_one_short(void) {
    bool result = time_elapsed(243, 0xFFFFFF00, 500);
    assert(!result);
}

static void test_across_wrap_exactly(void) {
    bool result = time_elapsed(244, 0xFFFFFF00, 500);
    assert(result);
}

static void test_zero_interval(void) {
    bool result = time_elapsed(123, 123, 0);  // Zero interval always true
    assert(result);
}

int main(void) {
    test_not_yet_elapsed();
    test_one_short_of_boundary();
    test_boundary();
    test_past_boundary();
    test_near_wrap();
    test_across_wrap_one_short();
    test_across_wrap_exactly();
    test_zero_interval();
    printf("All time_util tests passed\n");
    return 0;
}