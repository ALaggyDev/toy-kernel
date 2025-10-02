#include "prelude.h"

typedef struct {
    u16 isr_low; // The lower 16 bits of the ISR's address
    u16 kernel_cs; // The GDT segment selector that the CPU will load into CS before calling the ISR
    u8 ist; // The IST in the TSS that the CPU will load into RSP; set to zero for now
    u8 attributes; // Type and attributes; see the IDT page
    u16 isr_mid; // The higher 16 bits of the lower 32 bits of the ISR's address
    u32 isr_high; // The higher 32 bits of the ISR's address
    u32 reserved; // Set to zero
} __attribute__((packed)) idt_entry_t;

#define IDT_MAX_DESCRIPTORS 256

__attribute__((aligned(0x10))) static idt_entry_t idt[IDT_MAX_DESCRIPTORS]; // Create an array of IDT entries; aligned for performance

typedef struct {
    u16 limit;
    u64 base;
} __attribute__((packed)) idtr_t;

static idtr_t idtr;

#define GDT_OFFSET_KERNEL_CODE 0x08

void idt_set_descriptor(u8 vector, void* isr, u8 flags)
{
    idt_entry_t* descriptor = &idt[vector];

    descriptor->isr_low = (uint64_t)isr & 0xFFFF;
    descriptor->kernel_cs = GDT_OFFSET_KERNEL_CODE;
    descriptor->ist = 0;
    descriptor->attributes = flags;
    descriptor->isr_mid = ((uint64_t)isr >> 16) & 0xFFFF;
    descriptor->isr_high = ((uint64_t)isr >> 32) & 0xFFFFFFFF;
    descriptor->reserved = 0;
}

#define ISR_COUNT 22
extern void* isr_table[];
extern void isr_syscall();

void idt_init()
{
    idtr.base = (uintptr_t)&idt[0];
    idtr.limit = (uint16_t)sizeof(idt_entry_t) * IDT_MAX_DESCRIPTORS - 1;

    for (uint8_t vector = 0; vector < ISR_COUNT; vector++) {
        idt_set_descriptor(vector, isr_table[vector], 0b10001110);
    }

    idt_set_descriptor(0x80, (void*)isr_syscall, 0b11101110); // user-mode callable

    __asm__ volatile("lidt %0" : : "m"(idtr)); // load the new IDT
    __asm__ volatile("sti"); // set the interrupt flag
}
