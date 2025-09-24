#include "prelude.h"

// We will define 5 entries in the GDT:
// 0: Null segment
// 1: Kernel code segment
// 2: Kernel data segment
// 3: User code segment
// 4: User data segment

#define GDT_ENTRIES 5

static u64 gdt[GDT_ENTRIES];

typedef struct __attribute__((packed)) {
    u16 size;
    u64 offset;
} gdtr_t;

static gdtr_t gdtr;

void gdt_init() {
    // Null segment
    gdt[0] = 0;
    // Kernel code segment
    gdt[1] = 0b0000000000100000100110110000000000000000000000000000000000000000;
    // Kernel data segment
    gdt[2] = 0b0000000000000000100100110000000000000000000000000000000000000000;
    // User code segment
    gdt[3] = 0b0000000000100000111110110000000000000000000000000000000000000000;
    // User data segment
    gdt[4] = 0b0000000000000000111100110000000000000000000000000000000000000000;

    gdtr.offset = (u64)gdt;
    gdtr.size = sizeof(gdt) - 1;

    asm volatile("lgdt %0" : : "m"(gdtr));
}