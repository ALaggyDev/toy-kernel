#include "prelude.h"

extern void serial_printf(const char* fmt, ...);
extern __attribute__((noreturn)) void hcf();

static char* interrupt_names[] = {
    "Division Error",
    "Debug Exception",
    "NMI Interrupt",
    "Breakpoint",
    "Overflow",
    "BOUND Range Exceeded",
    "Invalid Opcode",
    "Device Not Available",
    "Double Fault",
    "Coprocessor Segment Overrun",
    "Invalid TSS",
    "Segment Not Present",
    "Stack-Segment Fault",
    "General Protection",
    "Page Fault",
    "Reserved",
    "x87 FPU Floating-Point Error",
    "Alignment Check",
    "Machine Check",
    "SIMD Floating-Point Exception",
    "Virtualization Exception",
    "Control Protection Exception"
};

struct interrupt_frame {
    u64 ip;
    u64 cs;
    u64 flags;
    u64 sp;
    u64 ss;
};

__attribute__((interrupt)) static void isr_0(struct interrupt_frame* frame, u64 error_code)
{
    serial_printf("Received interrupt: %s\n", interrupt_names[0]);
    hcf();
}

__attribute__((interrupt)) static void isr_1(struct interrupt_frame* frame, u64 error_code)
{
    serial_printf("Received interrupt: %s\n", interrupt_names[1]);
    hcf();
}

__attribute__((interrupt)) static void isr_2(struct interrupt_frame* frame, u64 error_code)
{
    serial_printf("Received interrupt: %s\n", interrupt_names[2]);
    hcf();
}

__attribute__((interrupt)) static void isr_3(struct interrupt_frame* frame, u64 error_code)
{
    serial_printf("Received interrupt: %s\n", interrupt_names[3]);
    hcf();
}

__attribute__((interrupt)) static void isr_4(struct interrupt_frame* frame, u64 error_code)
{
    serial_printf("Received interrupt: %s\n", interrupt_names[4]);
    hcf();
}

__attribute__((interrupt)) static void isr_5(struct interrupt_frame* frame, u64 error_code)
{
    serial_printf("Received interrupt: %s\n", interrupt_names[5]);
    hcf();
}

__attribute__((interrupt)) static void isr_6(struct interrupt_frame* frame, u64 error_code)
{
    serial_printf("Received interrupt: %s\n", interrupt_names[6]);
    hcf();
}

__attribute__((interrupt)) static void isr_7(struct interrupt_frame* frame, u64 error_code)
{
    serial_printf("Received interrupt: %s\n", interrupt_names[7]);
    hcf();
}

__attribute__((interrupt)) static void isr_8(struct interrupt_frame* frame, u64 error_code)
{
    serial_printf("Received interrupt: %s\n", interrupt_names[8]);
    hcf();
}

__attribute__((interrupt)) static void isr_9(struct interrupt_frame* frame, u64 error_code)
{
    serial_printf("Received interrupt: %s\n", interrupt_names[9]);
    hcf();
}

__attribute__((interrupt)) static void isr_10(struct interrupt_frame* frame, u64 error_code)
{
    serial_printf("Received interrupt: %s\n", interrupt_names[10]);
    hcf();
}

__attribute__((interrupt)) static void isr_11(struct interrupt_frame* frame, u64 error_code)
{
    serial_printf("Received interrupt: %s\n", interrupt_names[11]);
    hcf();
}

__attribute__((interrupt)) static void isr_12(struct interrupt_frame* frame, u64 error_code)
{
    serial_printf("Received interrupt: %s\n", interrupt_names[12]);
    hcf();
}

__attribute__((interrupt)) static void isr_13(struct interrupt_frame* frame, u64 error_code)
{
    serial_printf("Received interrupt: %s\n", interrupt_names[13]);
    hcf();
}

__attribute__((interrupt)) static void isr_14(struct interrupt_frame* frame, u64 error_code)
{
    serial_printf("Received interrupt: %s\n", interrupt_names[14]);
    hcf();
}

__attribute__((interrupt)) static void isr_15(struct interrupt_frame* frame, u64 error_code)
{
    serial_printf("Received interrupt: %s\n", interrupt_names[15]);
    hcf();
}

__attribute__((interrupt)) static void isr_16(struct interrupt_frame* frame, u64 error_code)
{
    serial_printf("Received interrupt: %s\n", interrupt_names[16]);
    hcf();
}

__attribute__((interrupt)) static void isr_17(struct interrupt_frame* frame, u64 error_code)
{
    serial_printf("Received interrupt: %s\n", interrupt_names[17]);
    hcf();
}

__attribute__((interrupt)) static void isr_18(struct interrupt_frame* frame, u64 error_code)
{
    serial_printf("Received interrupt: %s\n", interrupt_names[18]);
    hcf();
}

__attribute__((interrupt)) static void isr_19(struct interrupt_frame* frame, u64 error_code)
{
    serial_printf("Received interrupt: %s\n", interrupt_names[19]);
    hcf();
}

__attribute__((interrupt)) static void isr_20(struct interrupt_frame* frame, u64 error_code)
{
    serial_printf("Received interrupt: %s\n", interrupt_names[20]);
    hcf();
}

__attribute__((interrupt)) static void isr_21(struct interrupt_frame* frame, u64 error_code)
{
    serial_printf("Received interrupt: %s\n", interrupt_names[21]);
    hcf();
}

void* isr_table[] = {
    (void*)isr_0,
    (void*)isr_1,
    (void*)isr_2,
    (void*)isr_3,
    (void*)isr_4,
    (void*)isr_5,
    (void*)isr_6,
    (void*)isr_7,
    (void*)isr_8,
    (void*)isr_9,
    (void*)isr_10,
    (void*)isr_11,
    (void*)isr_12,
    (void*)isr_13,
    (void*)isr_14,
    (void*)isr_15,
    (void*)isr_16,
    (void*)isr_17,
    (void*)isr_18,
    (void*)isr_19,
    (void*)isr_20,
    (void*)isr_21
};