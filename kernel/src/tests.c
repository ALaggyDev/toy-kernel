#include "pmm.h"
#include "serial.h"
#include "paging.h"
#include "klibc.h"

static void test_serial()
{
    serial_puts("Hello, World!\n");
    serial_printf("Hello %c %s\n", 'b', "String");
    int a = 42;
    serial_printf("Number: %p\n", &a);
}

static void test_page_alloc()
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

static void test_interrupt()
{
    asm volatile("int 0x2");
    // asm volatile(
    //     "mov %rax, 1\n\t"
    //     "xor %rcx, %rcx\n\t"
    //     "div %rcx\n\t");
}

static void test_paging() {
    void* dummy_page_1 = pmm_malloc();
    memcpy(dummy_page_1, "Here's the first page!\n", 24);
    void* dummy_page_2 = pmm_malloc();
    memcpy(dummy_page_2, "Paging works!\n", 15);

    // Create a new page table.
    page_table_t* page_table = alloc_empty_page_table();
    page_table_map_kernel_pages(page_table);

    page_table_set_entry(page_table, 0x400000, (u64)dummy_page_1, 0b111, false); // present + rw + user
    page_table_set_entry(page_table, 0x800000, (u64)dummy_page_2, 0b111, false); // present + rw + user

    // Switch to our new page table.
    asm volatile("mov %%cr3, %0" : : "r"(v2p((u64)page_table)));

    // Check if we can access the new pages.
    serial_puts((char*)0x400000);
    serial_puts((char*)0x800000);
    memcpy((char*)0x400000, "And we can modify the page!\n", 29);
    serial_puts((char*)0x400000);
}

static void test_user_mode() {
    extern void create_new_user_mode_process();
    create_new_user_mode_process();
}

void do_test()
{
    test_serial();
    // test_page_alloc();
    // test_interrupt();
    // test_paging();
    test_user_mode();
}