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
    bool put_ok = rb_put(&rb, byte);
    assert(put_ok);
    bool get_ok = rb_get(&rb, &out_byte);
    bool got = (byte == out_byte);
    assert(get_ok);
    assert(got);
}

static void test_fifo(void) {
    uint8_t ins[5] = {1, 2, 3, 4, 5};
    uint8_t outs[5];
    ring_buffer_t rb;
    rb_init(&rb);
    for (int i = 0; i < 5; i++) {
        bool ok = rb_put(&rb, ins[i]);
        assert(ok);
    }
    for (int i = 0; i < 5; i++) {
        bool ok = rb_get(&rb, &outs[i]);
        assert(ok);
        assert (ins[i] == outs[i]);
    }
}

static void test_fill_to_rb_size(void) {
    ring_buffer_t rb;
    rb_init(&rb);
    for (int i = 0; i < RB_SIZE; i++) {
        bool ok = rb_put(&rb, i);
        assert(ok);
    }
}

static void test_put_on_full(void) {
    ring_buffer_t rb;
    rb_init(&rb);
    const uint8_t byte = 1;
    uint8_t out_byte[RB_SIZE];
    for (int i = 0; i < RB_SIZE; i++) {
        rb_put(&rb, i);
    }
    bool ok = rb_put(&rb, byte);
    assert(!ok);

    bool got = true;
    for (int i = 0; i < RB_SIZE; i++) {
        rb_get(&rb, &out_byte[i]);
        if (out_byte[i] != i) {
            got = false;
            break;
        }
    }
    assert(got);

    ok = rb_get(&rb, NULL);  // Check buffer is empty
    assert(!ok);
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

    for (int i = 100; i < 100 + RB_SIZE; i++) {
        rb_get(&rb, &out_byte);
        assert(out_byte == i);
    }
}

static void test_free_running_wrap(void) {
    ring_buffer_t rb;
    rb_init(&rb);
    uint8_t out_byte;

    for (int i = 0; i < 250; i++) {  // get to index 250
        rb_put(&rb, 1);
        rb_get(&rb, &out_byte);
    }

    for (int i = 0; i < 10; i++) {  // head wraps to 5, tail is at 250
        bool ok = rb_put(&rb, i);
        assert(ok);  // Make sure the puts still succeed
    }

    for (int i = 0; i < 10; i++) {  // Check they come out in the right order, and that gets are okay
        bool ok = rb_get(&rb, &out_byte);
        assert(ok);
        assert(i == out_byte);
    }
}

static void test_stress(void) {
    ring_buffer_t rb;
    rb_init(&rb);
    uint8_t out_byte;
    for (int i = 0; i < 1000; i++) {
        for (int j = 0; j < RB_SIZE; j++) {
            rb_put(&rb, j);
        }
        for (int j = 0; j < RB_SIZE; j++) {
            rb_get(&rb, &out_byte);
        }
    }
}

int main(void) {
    test_new_buffer_is_empty();
    test_put_get_buffer();
    test_fifo();
    test_fill_to_rb_size();
    test_put_on_full();
    test_wrap_around();
    test_free_running_wrap();
    test_stress();
    printf("All ring buffer tests passed\n");
    return 0;
}
