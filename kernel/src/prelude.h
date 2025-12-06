#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef size_t usize;

#define PAGE_SIZE 4096

// Translate a physical address into virtual address.
static inline u64 p2v(u64 paddr)
{
    extern u64 hhdm_offset;
    return paddr + hhdm_offset;
}

// Translate a virtual address into physical address.
static inline u64 v2p(u64 vaddr)
{
    extern u64 hhdm_offset;
    return vaddr - hhdm_offset;
}

#define PREV_ALIGN(addr, align) ((addr) & ~((align) - 1))
#define NEXT_ALIGN(addr, align) (((addr) + (align) - 1) & ~((align) - 1))
#define LOG2_FLOOR(num) (63 - __builtin_clzll(num))
#define LOG2_CEIL(num) (64 - __builtin_clzll((num) - 1))

extern void serial_printf(const char* fmt, ...);
#define printk serial_printf