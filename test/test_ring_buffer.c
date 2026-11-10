#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include "../lib/ring_buffer.h"

static void test_new_buffer_is_empty(void) {
    ring_buffer_t rb;
    rb_init(&rb);
    uint8_t byte;
    bool got = rb_get(&rb, &byte);
    assert(!got);
}

static void test_put_get_buffer(void) {
    uint8_t byte = 5;
    uint8_t out_byte;
    ring_buffer_t rb;
    rb_init(&rb);
    rb_put(&rb, byte);
    bool ok = rb_get(&rb, &out_byte);
    bool got = (byte == out_byte);
    assert(got);
    assert(ok);
}

static void test_fifo(void) {
    uint8_t ins[5] = {1, 2, 3, 4, 5};
    uint8_t outs[5];
    ring_buffer_t rb;
    rb_init(&rb);
    for (int i = 0; i < 5; i++) {
        rb_put(&rb, ins[i]);
    }
    bool got = true;
    for (int i = 0; i < 5; i++) {
        rb_get(&rb, &outs[i]);
        if (ins[i] != outs[i]) {
            got = false;
            break;
        }
    }
    assert(got);
}

static void test_fill_to_rb_size(void) {
    ring_buffer_t rb;
    rb_init(&rb);
    for (int i = 0; i < RB_SIZE; i++) {
        rb_put(&rb, i);
    }
}

static void test_put_on_full(void) {
    ring_buffer_t rb;
    rb_init(&rb);
    const uint8_t byte = 1;
    uint8_t want[RB_SIZE];
    uint8_t out_byte[RB_SIZE];
    for (int i = 0; i < RB_SIZE; i++) {
        rb_put(&rb, i);
    }
    const bool ok = rb_put(&rb, byte);
    assert(!ok);

    bool got = true;
    for (int i = 0; i < RB_SIZE; i++) {
        want[i] = i;
        rb_get(&rb, &out_byte[i]);
        if (out_byte[i] != want[i]) {
            got = false;
            break;
        }
    }
    assert(got);
}

static void test_wrap_around(void) {
    ring_buffer_t rb;
    rb_init(&rb);
    uint8_t out_byte;
    for (int i = 0; i < RB_SIZE; i++) {
        rb_put(&rb, i);
    }
    for (int i = 0; i < RB_SIZE; i++) {
        rb_get(&rb, &out_byte);
    }
    bool got = true;
    for (int i = 100; i < 100 + RB_SIZE; i++) {
        if (rb_put(&rb, i) == false) {
            got = false;
        }
    }
    assert(got);
}

int main(void) {
    test_new_buffer_is_empty();
    test_put_get_buffer();
    test_fifo();
    test_fill_to_rb_size();
    test_put_on_full();
    test_wrap_around();
    printf("All ring buffer tests passed\n");
    return 0;
}
