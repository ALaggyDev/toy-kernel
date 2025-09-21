#include "klibc.h"
#include "pmm.h"
#include "prelude.h"
#include "serial.h"
#include <limine.h>

// Set the base revision to 3, this is recommended as this is the latest
// base revision described by the Limine boot protocol specification.
// See specification for further info.

__attribute__((used, section(".limine_requests"))) static volatile LIMINE_BASE_REVISION(3);

// The Limine requests can be placed anywhere, but it is important that
// the compiler does not optimise them away, so, usually, they should
// be made volatile or equivalent, _and_ they should be accessed at least
// once or marked as used with the "used" attribute as done here.

// Request start marker
__attribute__((used, section(".limine_requests_start"))) static volatile LIMINE_REQUESTS_START_MARKER;

// Requests

__attribute__((used, section(".limine_requests"))) volatile struct limine_memmap_request memmap_request = {
    .id = LIMINE_MEMMAP_REQUEST,
    .revision = 0
};

__attribute__((used, section(".limine_requests"))) volatile struct limine_hhdm_request hhdm_request = {
    .id = LIMINE_HHDM_REQUEST,
    .revision = 0
};

// Request end marker
__attribute__((used, section(".limine_requests_end"))) static volatile LIMINE_REQUESTS_END_MARKER;

// Halt and catch fire function.
__attribute__((noreturn)) void hcf(void)
{
    for (;;) {
        asm("hlt");
    }
}

extern void idt_init();

static void do_init()
{
    idt_init();
}

static void test_page()
{
    void* page_a = pmm_malloc();
    void* page_b = pmm_malloc();
    void* page_c = pmm_malloc();

    pmm_free(page_b);
    pmm_free(page_a);
    pmm_free(page_c);

    pmm_malloc();
    pmm_malloc();
}

static void test_serial()
{
    serial_init();
    serial_puts("Hello, World!\n");
    serial_printf("Hello %c %s\n", 'b', "String");
    int a = 42;
    serial_printf("Number: %p\n", &a);
}

static void test_interrupt()
{
    // asm volatile("int $0x2");
    asm volatile(
        "mov $1, %rax\n\t"
        "xor %rcx, %rcx\n\t"
        "div %rcx\n\t");
}

static void test()
{
    test_page();
    test_serial();
    test_interrupt();
}

// The following will be our kernel's entry point.
// If renaming kmain() to something else, make sure to change the
// linker script accordingly.
void kmain()
{
    // Ensure the bootloader actually understands our base revision (see spec).
    if (LIMINE_BASE_REVISION_SUPPORTED == false) {
        hcf();
    }

    // Ensure we have memmap and hhdm responses.
    if (memmap_request.response == NULL || hhdm_request.response == NULL) {
        hcf();
    }

    // Initialize kernel.
    do_init();

    test();

    // We're done, just hang...
    hcf();
}