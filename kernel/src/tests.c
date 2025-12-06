#include "serial.h"
#include "page_allocator.h"
#include "paging.h"
#include "klibc.h"
#include "task.h"

static void test_serial()
{
    printk("Hello, World!\n");
    printk("Hello %c %s\n", 'b', "String");
    int a = 42;
    printk("Number: %p\n", &a);
}

static void test_page_alloc()
{
    void* page_1 = alloc_page();
    void* page_2 = alloc_page();
    void* page_3 = alloc_page();

    printk("Allocated pages: %p, %p, %p\n", page_1, page_2, page_3);

    free_page(page_2);
    free_page(page_1);
    free_page(page_3);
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
    void* dummy_page_1 = alloc_page();
    memcpy(dummy_page_1, "Here's the first page!\n", 24);
    void* dummy_page_2 = alloc_page();
    memcpy(dummy_page_2, "Paging works!\n", 15);

    // Create a new page table.
    page_table_t* page_table = alloc_empty_page_table();
    page_table_map_kernel_pages(page_table);

    page_table_set_entry(page_table, 0x400000, (u64)dummy_page_1, 0b111, false); // present + rw + user
    page_table_set_entry(page_table, 0x800000, (u64)dummy_page_2, 0b111, false); // present + rw + user

    // Switch to our new page table.
    asm volatile("mov %%cr3, %0" : : "r"(v2p((u64)page_table)));

    // Check if we can access the new pages.
    printk("%s", (char*)0x400000);
    printk("%s", (char*)0x800000);
    memcpy((char*)0x400000, "And we can modify the page!\n", 29);
    printk("%s", (char*)0x400000);
}

static void test_task() {
    extern task_t* actual_create_task_1();
    extern task_t* actual_create_task_2();
    extern void switch_to(task_t* task);
    extern task_t* TASKS[];

    task_t* task_1 = actual_create_task_1();
    task_t* task_2 = actual_create_task_2();

    TASKS[0] = task_1;
    TASKS[1] = task_2;

    switch_to(task_1);
}
void do_test()
{
    test_serial();
    test_page_alloc();
    // test_interrupt();
    // test_paging();
    // test_task();
    extern void test_elf();
    test_elf();
}