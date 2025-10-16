#include "isr.h"
#include "prelude.h"
#include "task.h"

static void syscall_print(interrupt_state_t* state)
{
    printk("Syscall 0 (print) received!\n");
}

static void syscall_yield(interrupt_state_t* state)
{
    printk("Syscall 1 (yield) received!\n");

    extern task_t* TASKS[];
    extern task_t* current_task;
    extern void switch_to(task_t * task);
    if (TASKS[0] == current_task) {
        switch_to(TASKS[1]);
    } else {
        switch_to(TASKS[0]);
    }
}

static void syscall_exit(interrupt_state_t* state)
{
    printk("Syscall 2 (exit) received!\n");
}

typedef void (*syscall_handler_t)(interrupt_state_t* state);
syscall_handler_t syscall_table[] = {
    [0] = syscall_print,
    [1] = syscall_yield,
    [2] = syscall_exit,
};
#define NUM_OF_SYSCALLS (sizeof(syscall_table) / sizeof(syscall_handler_t))

void handle_syscall(interrupt_state_t* state)
{
    printk("int 0x80 (syscall) received!\n");

    u64 num = state->rax;
    if (num >= NUM_OF_SYSCALLS || syscall_table[num] == NULL) {
        printk("Invalid syscall number: %d\n", num);
        return;
    }

    syscall_table[num](state);
}