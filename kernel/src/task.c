#include "task.h"
#include "isr.h"
#include "paging.h"
#include "page_allocator.h"
#include "tss.h"
#include "klibc.h"

extern tss_t tss;

static u64 total_id = 0;

// KSTACK_SIZE must be equal to PAGE_SIZE for now
#define KSTACK_SIZE PAGE_SIZE

void init_new_task(task_t* task, u64 rip, u64 rsp)
{
    task->id = total_id++;

    task->status = TASK_STATUS_NEW;

    task->addr_space = alloc_empty_page_table();
    page_table_map_kernel_pages(task->addr_space);

    task->kstack_end = (u64)alloc_page() + KSTACK_SIZE;
    task->kstack_len = KSTACK_SIZE;

    interrupt_state_t* state = (interrupt_state_t*)(task->kstack_end) - 1;
    *state = (interrupt_state_t) {
        .rax = 0,
        .rbx = 0,
        .rcx = 0,
        .rdx = 0,
        .rsi = 0,
        .rdi = 0,
        .rbp = 0,
        .r8 = 0,
        .r9 = 0,
        .r10 = 0,
        .r11 = 0,
        .r12 = 0,
        .r13 = 0,
        .r14 = 0,
        .r15 = 0,

        .err_code = 0,
        .rip = rip,
        .cs = 0x18 | 3,
        .rflags = 0x202,
        .rsp = rsp,
        .ss = 0x20 | 3,
    };

    task->krsp = (u64)state;
}

task_t* actual_create_task_1()
{
    task_t* task = alloc_page(); // Wasteful

    u64 code_addr = 0x400000; // User-space code address.
    u64 ustack_addr = 0x800000 - PAGE_SIZE; // User-space

    init_new_task(task, code_addr, ustack_addr + PAGE_SIZE);

    // Setup user code page.
    void* code_page = alloc_page();
    memset(code_page, 0, PAGE_SIZE);
    *(u64*)code_page = 0x80cd80cd01b0; // mov al, 1; int 0x80; int 0x80
    page_table_set_entry(task->addr_space, code_addr, (u64)code_page, 0b111, false); // present + rw + user

    // Setup user stack page.
    void* ustack_page = alloc_pages(1);
    memset(ustack_page, 0, 2 * PAGE_SIZE);
    page_table_set_entry(task->addr_space, ustack_addr, (u64)ustack_page, 0b111, false); // present + rw + user

    return task;
}

task_t* actual_create_task_2()
{
    task_t* task = alloc_page(); // Wasteful

    u64 code_addr = 0x500000; // User-space code address.
    u64 ustack_addr = 0x900000 - PAGE_SIZE; // User-space

    init_new_task(task, code_addr, ustack_addr + PAGE_SIZE);

    // Setup user code page.
    void* code_page = alloc_page();
    memset(code_page, 0, PAGE_SIZE);
    *(u64*)code_page = 0x80cd01b080cd01b0; // mov al, 1; int 0x80; mov al, 1; int 0x80
    page_table_set_entry(task->addr_space, code_addr, (u64)code_page, 0b111, false); // present + rw + user

    // Setup user stack page.
    void* ustack_page = alloc_pages(1);
    memset(ustack_page, 0, 2 * PAGE_SIZE);
    page_table_set_entry(task->addr_space, ustack_addr, (u64)ustack_page, 0b111, false); // present + rw + user

    return task;
}

task_t* TASKS[] = { NULL, NULL };

extern tss_t tss;

task_t* current_task;

void switch_to(task_t* task)
{
    // TODO: Handle red zone & interrupts happening in between

    if (current_task != NULL) {
        asm volatile(
            // note that we only need to save callee-saved registers

            // save registers of old task
            "pushfq\n"
            "push r15\n"
            "push r14\n"
            "push r13\n"
            "push r12\n"
            "push rbp\n"
            "push rbx\n"

            // save rsp of old task
            "mov [%0], %%rsp\n"

            :
            : "m"(current_task->krsp)
            : "memory");
    }

    // set current task to new task
    current_task = task;

    if (task->status == TASK_STATUS_NEW) {
        task->status = TASK_STATUS_OLD;

        asm volatile(
            // switch page table
            "mov %%cr3, %0\n"

            // set tss rsp0
            "mov [%1], %2\n"

            // load rsp of new task
            "mov %%rsp, [%3]\n"

            "jmp common_exit\n"

            :
            : "r"(v2p((u64)current_task->addr_space)),
            "m"(tss.rsp0),
            "r"(task->kstack_end),
            "m"(task->krsp)
            : "memory");
    } else {
        asm volatile(
            // switch page table
            "mov %%cr3, %0\n"

            // set tss rsp0
            "mov [%1], %2\n"

            // load rsp of new task
            "mov %%rsp, [%3]\n"

            // restore registers of old task
            "pop rbx\n"
            "pop rbp\n"
            "pop r12\n"
            "pop r13\n"
            "pop r14\n"
            "pop r15\n"
            "popfq\n"

            :
            : "r"(v2p((u64)current_task->addr_space)),
            "m"(tss.rsp0),
            "r"(task->kstack_end),
            "m"(task->krsp)
            : "memory");
    }
}
