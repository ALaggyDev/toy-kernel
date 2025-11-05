#pragma once
#include "prelude.h"

typedef struct {
    u8* buf;
} bitmap_t;

// For all of these methods, no bounds checking is performed. The caller must ensure the index is within bounds!

static inline bool bitmap_get_bit(bitmap_t bitmap, usize index)
{
    return (bitmap.buf[index / 8] >> (index % 8)) & 1;
}

static inline void bitmap_set_bit(bitmap_t bitmap, usize index, bool value)
{
    if (value) {
        bitmap.buf[index / 8] |= (1 << (index % 8));
    } else {
        bitmap.buf[index / 8] &= ~(1 << (index % 8));
    }
}

static inline void bitmap_xor_bit(bitmap_t bitmap, usize index)
{
    bitmap.buf[index / 8] ^= (1 << (index % 8));
}