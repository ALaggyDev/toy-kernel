#include "paging.h"
#include "prelude.h"
#include "tss.h"
#include "pmm.h"

typedef struct {
    u64 rip;
    u64 cs;
    u64 rflags;
    u64 rsp;
    u64 ss;
} cpu_state_t;

extern tss_t tss;

void create_new_user_mode_process()
{
    u64 code_addr = 0x400000; // User-space code address.
    u64 ustack_addr = 0x800000 - PAGE_SIZE; // User-space stack address.

    // Create a new page table for the process.
    page_table_t* page_table = alloc_empty_page_table();
    page_table_map_kernel_pages(page_table);

    // Setup code page.
    void* code_page = pmm_calloc();
    // *(u32*)code_page = 0xfceb90f3; // pause; jmp 0x0
    *(u32*)code_page = 0xf480cd; // int 0x80; hlt
    page_table_set_entry(page_table, code_addr, (u64)code_page, 0b111, false); // present + rw + user

    // Setup user stack page.
    void* ustack_page = pmm_calloc(); // Only 1 page for now. We will fix this later.
    page_table_set_entry(page_table, ustack_addr, (u64)ustack_page, 0b111, false); // present + rw + user

    // Setup kernel stack page.
    void* kstack_page = pmm_malloc(); // Only 1 page for now. We will fix this later.
    // TODO: Map it into the page table.
    
    tss.rsp0 = (u64)kstack_page + PAGE_SIZE;
    *((cpu_state_t*)(kstack_page + PAGE_SIZE) - 1) = (cpu_state_t) {
        .rip = code_addr,
        .cs = 0x18 | 3,
        .rflags = 0x202,
        .rsp = ustack_addr + PAGE_SIZE,
        .ss = 0x20 | 3,
    };

    // Switch to the new page table.
    asm volatile("mov %%cr3, %0" : : "r"(v2p((u64)page_table)));

    // Switch to user mode.
    u64 rsp = (u64)kstack_page + PAGE_SIZE - sizeof(cpu_state_t);
    asm volatile(
        "mov %%rsp, %0\n\t"
        "iretq\n\t"
        :
        : "r"(rsp));
}