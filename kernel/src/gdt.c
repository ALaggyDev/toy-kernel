#include "prelude.h"
#include "tss.h"

// We will define 7 entries in the GDT:
// 0: Null segment
// 1: Kernel code segment
// 2: Kernel data segment
// 3: User code segment
// 4: User data segment
// 5: Task State Segment (lower half)
// 6: Task State Segment (higher half)

#define GDT_ENTRIES 7

static u64 gdt[GDT_ENTRIES];

typedef struct __attribute__((packed)) {
    u16 size;
    u64 offset;
} gdtr_t;

static gdtr_t gdtr;

tss_t tss;

static u64 segment_descriptor(u32 base, u32 limit, u8 access, u8 flags)
{
    u64 descriptor = 0;
    descriptor |= (limit & 0xFFFF); // Limit bits 0-15
    descriptor |= (base & 0xFFFFFF) << 16; // Base bits 0-23
    descriptor |= ((u64)access) << 40; // Access byte
    descriptor |= ((u64)(limit >> 16) & 0xF) << 48; // Limit bits 16-19
    descriptor |= ((u64)(flags & 0xF)) << 52; // Flags
    descriptor |= ((u64)(base >> 24) & 0xFF) << 56; // Base bits 24-31
    return descriptor;
}

void gdt_init()
{
    // Null segment
    gdt[0] = 0;
    // Kernel code segment
    gdt[1] = segment_descriptor(0, 0, 0b10011011, 0b0010);
    // Kernel data segment
    gdt[2] = segment_descriptor(0, 0, 0b10010011, 0b0000);
    // User code segment
    gdt[3] = segment_descriptor(0, 0, 0b11111011, 0b0010);
    // User data segment
    gdt[4] = segment_descriptor(0, 0, 0b11110011, 0b0000);
    // TSS segment
    gdt[5] = segment_descriptor((u32)(u64)&tss, sizeof(tss_t) - 1, 0b10001001, 0b0000);
    gdt[6] = ((u64)&tss) >> 32;

    gdtr.offset = (u64)gdt;
    gdtr.size = sizeof(gdt) - 1;

    // Load GDT
    asm volatile("lgdt %0" : : "m"(gdtr));

    // Load TSS
    asm volatile(
        "mov ax, 0x28\n\t"
        "ltr ax\n\t"
        :
        :
        : "ax");
}