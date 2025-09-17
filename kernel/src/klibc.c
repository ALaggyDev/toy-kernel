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

void itoa(i32 value, u8* result, i32 base)
{
    // check that the base if valid
    if (base < 2 || base > 36) {
        *result = '\0';
        return;
    }

    u8 *ptr = result, *ptr1 = result, tmp_char;
    i32 tmp_value;

    do {
        tmp_value = value;
        value /= base;
        *ptr++ = "zyxwvutsrqponmlkjihgfedcba9876543210123456789abcdefghijklmnopqrstuvwxyz"[35 + (tmp_value - value * base)];
    } while (value);

    // Apply negative sign
    if (base == 10 && tmp_value < 0)
        *ptr++ = '-';
    *ptr-- = '\0';
    while (ptr1 < ptr) {
        tmp_char = *ptr;
        *ptr-- = *ptr1;
        *ptr1++ = tmp_char;
    }
}

void ltoa(i64 value, u8* result, i64 base)
{
    // check that the base if valid
    if (base < 2 || base > 36) {
        *result = '\0';
        return;
    }

    u8 *ptr = result, *ptr1 = result, tmp_char;
    i64 tmp_value;

    do {
        tmp_value = value;
        value /= base;
        *ptr++ = "zyxwvutsrqponmlkjihgfedcba9876543210123456789abcdefghijklmnopqrstuvwxyz"[35 + (tmp_value - value * base)];
    } while (value);

    // Apply negative sign
    if (base == 10 && tmp_value < 0)
        *ptr++ = '-';
    *ptr-- = '\0';
    while (ptr1 < ptr) {
        tmp_char = *ptr;
        *ptr-- = *ptr1;
        *ptr1++ = tmp_char;
    }
}