#include "prelude.h"

void* memcpy(void* restrict dest, const void* restrict src, usize n)
{
    u8* restrict pdest = (u8* restrict)dest;
    const u8* restrict psrc = (const u8* restrict)src;

    for (usize i = 0; i < n; i++) {
        pdest[i] = psrc[i];
    }

    return dest;
}

void* memset(void* s, int c, usize n)
{
    u8* p = (u8*)s;

    for (usize i = 0; i < n; i++) {
        p[i] = (u8)c;
    }

    return s;
}

void* memmove(void* dest, const void* src, usize n)
{
    u8* pdest = (u8*)dest;
    const u8* psrc = (const u8*)src;

    if (src > dest) {
        for (usize i = 0; i < n; i++) {
            pdest[i] = psrc[i];
        }
    } else if (src < dest) {
        for (usize i = n; i > 0; i--) {
            pdest[i - 1] = psrc[i - 1];
        }
    }

    return dest;
}

int memcmp(const void* s1, const void* s2, usize n)
{
    const u8* p1 = (const u8*)s1;
    const u8* p2 = (const u8*)s2;

    for (usize i = 0; i < n; i++) {
        if (p1[i] != p2[i]) {
            return p1[i] < p2[i] ? -1 : 1;
        }
    }

    return 0;
}

void ultoa(u64 value, u8* result, u64 base)
{
    // check that the base if valid
    if (base < 2 || base > 36) {
        *result = '\0';
        return;
    }

    u8 *old_ptr = result;

    do {
        u64 rem = value % base;
        *result++ = rem < 10 ? '0' + rem : 'a' + (rem - 10);
        value /= base;
    } while (value);

    *result-- = '\0';
    while (old_ptr < result) {
        u8 tmp = *result;
        *result-- = *old_ptr;
        *old_ptr++ = tmp;
    }
}

void ltoa_10(i64 value, u8* result)
{
    if (value < 0) {
        // Technically in C, if value is INT64_MIN, -value is considered undefined behavior. (not guaranteed to return back INT64_MIN)
        // However, it works perfectly well on basically every computer in the world. So who cares?
        *result++ = '-';
        ultoa((u64)(-value), result, 10);
    } else {
        ultoa((u64)value, result, 10);
    }
}