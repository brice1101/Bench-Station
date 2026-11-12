#include "ring_buffer.h"

#include <iso646.h>
#include <stddef.h>
#include <stdint.h>

void rb_init(ring_buffer_t *rb) {
    if (rb) {
        rb->head = 0;
        rb->tail = 0;
    }
}

bool rb_get(ring_buffer_t *rb, uint8_t *out) {

    if (!rb) {
        return false;
    }

    if (rb->head == rb->tail) {  // ring buffer is empty
        return false;
    }

    uint8_t slot = rb->tail & (RB_SIZE - 1);
    *out = rb->data[slot];

    rb->tail++;
    return true;
}

bool rb_put(ring_buffer_t *rb, uint8_t in) {

    if (!rb) {
        return false;
    }

    uint8_t current_size = rb->head - rb->tail;
    if (current_size >= RB_SIZE) {
        return false;
    }

    uint8_t slot = rb->head & (RB_SIZE - 1);
    rb->data[slot] = in;

    rb->head++;
    return true;
}