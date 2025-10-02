#include "isr.h"

void handle_syscall(interrupt_state_t* state)
{
    serial_puts("int 0x80 (syscall) received!\n");

    serial_printf("RIP: %p\n", state->rip);
}