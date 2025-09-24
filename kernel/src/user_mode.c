#include "paging.h"
#include "prelude.h"
#include "pmm.h"

typedef struct {
    // u64 r15;
    // u64 r14;
    // u64 r13;
    // u64 r12;
    // u64 r11;
    // u64 r10;
    // u64 r9;
    // u64 r8;
    // u64 rdi;
    // u64 rsi;
    // u64 rbp;
    // u64 rdx;
    // u64 rcx;
    // u64 rbx;
    // u64 rax;

    // Interrupt number and error code would be pushed here by the interrupt handler.

    u64 rip;
    u64 cs;
    u64 rflags;
    u64 rsp;
    u64 ss;
} cpu_state_t;

void create_new_user_mode_process()
{
    u64 code_addr = 0x400000; // User-space code address.
    u64 stack_addr = 0x800000 - PAGE_SIZE; // User-space stack address.

    // Create a new page table for the process.
    page_table_t* page_table = alloc_empty_page_table();
    page_table_map_kernel_pages(page_table);

    // Setup code page.
    void* code_page = pmm_calloc();
    *(u32*)code_page = 0xfceb90f3; // pause; jmp 0x0
    page_table_set_entry(page_table, code_addr, (u64)code_page, 0b111, false); // present + rw + user

    // Setup stack page.
    void* stack_page = pmm_calloc(); // Only 1 page for now. We will fix this later.
    // For now, the kernel just uses the user stack for interrupts too. This is bad for security but we will fix this later.
    *((cpu_state_t*)(stack_page + PAGE_SIZE) - 1) = (cpu_state_t) {
        .rip = code_addr,
        .cs = 0x18 | 3,
        .rflags = 0x202,
        .rsp = stack_addr + PAGE_SIZE,
        .ss = 0x20 | 3,
    };
    page_table_set_entry(page_table, stack_addr, (u64)stack_page, 0b111, false); // present + rw + user

    // Switch to the new page table.
    asm volatile("mov %%cr3, %0" : : "r"(v2p((u64)page_table)));

    // Switch to user mode.
    u64 rsp = stack_addr + PAGE_SIZE - sizeof(cpu_state_t);
    asm volatile(
        "mov %%rsp, %0\n\t"
        "iretq\n\t"
        :
        : "r"(rsp));
}