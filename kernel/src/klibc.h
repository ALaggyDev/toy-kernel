#pragma once
#include "prelude.h"

void* memcpy(void* dest, const void* src, usize n);
void* memset(void* s, int c, usize n);
void* memmove(void* dest, const void* src, usize n);
int memcmp(const void* s1, const void* s2, usize n);

void itoa(i32 value, u8* result, u32 base);
void ltoa(i64 value, u8* result, u64 base);