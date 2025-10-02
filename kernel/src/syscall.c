#include "isr.h"
#include "prelude.h"

void handle_syscall(interrupt_state_t* state)
{
    printk("int 0x80 (syscall) received!\n");

    printk("RIP: %p\n", state->rip);
}