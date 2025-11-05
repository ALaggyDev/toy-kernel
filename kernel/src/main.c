#include "klibc.h"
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

// Requests

__attribute__((used, section(".limine_requests"))) volatile struct limine_memmap_request memmap_request = {
    .id = LIMINE_MEMMAP_REQUEST,
    .revision = 0
};

__attribute__((used, section(".limine_requests"))) volatile struct limine_hhdm_request hhdm_request = {
    .id = LIMINE_HHDM_REQUEST,
    .revision = 0
};

// Request start marker
__attribute__((used, section(".limine_requests_start"))) static volatile LIMINE_REQUESTS_START_MARKER;

// Request end marker
__attribute__((used, section(".limine_requests_end"))) static volatile LIMINE_REQUESTS_END_MARKER;

// The HHDM offset, used for translation between physical and virtual addresses.
u64 hhdm_offset;

// Halt and catch fire function.
__attribute__((noreturn)) void hcf(void)
{
    for (;;) {
        asm("hlt");
    }
}

extern int serial_init();
extern void gdt_init();
extern void idt_init();
extern void page_allocator_init();
extern void paging_init();

extern void do_test();

static void do_init()
{
    // Get the HHDM offset.
    hhdm_offset = hhdm_request.response->offset;

    serial_init();
    gdt_init();
    idt_init();

    for (u64 i = 0; i < memmap_request.response->entry_count; i++) {
        struct limine_memmap_entry* entry = memmap_request.response->entries[i];
        if (entry->base == 0x100000) {
            page_allocator_init(p2v(entry->base), entry->length);
            goto cont;
        }
    }
    printk("Page allocator: No suitable memory entry found!\n");
    hcf();
cont:

    paging_init();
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

    do_test();

    // We're done, just hang...
    hcf();
}