#include "paging.h"
#include "page_allocator.h"
#include "klibc.h"

// The proper Intel naming for these paging structures are: (in order)
//    Page Map Level 4 (PML4)
// -> Page Directory Pointer Table (PDPT)
// -> Page Directory (PD)
// -> Page Table (PT)
// For simplicity though, we are not going to use these names.

// TODO: Free page tables when no longer needed.

static page_table_t* kernel_page_table; // The virtual address of the kernel's P4 page table.

void paging_init()
{
    // Get the kernel P4 page table in cr3.
    u64 cr3;
    asm volatile("mov %0, %%cr3" : "=r"(cr3));

    kernel_page_table = (page_table_t*)p2v(cr3);
}

// flags is 12 bits
page_entry_t construct_pe_t(u64 paddr, u64 flags, bool execute_disable)
{
    return (paddr & 0x000ffffffffff000) | (flags & 0xfff) | (((u64)execute_disable) << 63);
}

// Allocates and returns the virtual address of the new empty page table.
page_table_t* alloc_empty_page_table()
{
    void* page = alloc_page();
    memset(page, 0, PAGE_SIZE);
    return (page_table_t*)page;
}

// Maps a virtual page in the address space to a physical page (given in virtual address) with the given flags.
void page_table_set_entry(page_table_t* table, u64 addr_space_vaddr, u64 page_vaddr, u64 flags, bool execute_disable)
{
    for (u64 level = 4; level >= 1; level--) {
        u64 index = (addr_space_vaddr >> (12 + (level - 1) * 9)) & 0x1ff;
        page_entry_t entry = table->entries[index];

        if (level == 1) { // P1
            table->entries[index] = construct_pe_t(v2p(page_vaddr), flags, execute_disable);
            return;
        }

        if (!(entry & 1)) { // not present
            page_table_t* new_table = alloc_empty_page_table();
            table->entries[index] = construct_pe_t(v2p((u64)new_table), 0b111, false); // present + rw + user
            table = new_table;
        } else { // present
            table = (page_table_t*)p2v(entry & 0x000ffffffffff000);
        }
    }
}

void page_table_set_entries(page_table_t* table, u64 addr_space_vaddr, u64 page_vaddr, u64 page_num, u64 flags, bool execute_disable)
{
    for (u64 i = 0; i < page_num; i++) {
        page_table_set_entry(table, addr_space_vaddr + i * PAGE_SIZE, page_vaddr + i * PAGE_SIZE, flags, execute_disable);
    }
}

// Maps the kernel address space into the given page table.
void page_table_map_kernel_pages(page_table_t* table)
{
    // Technically, in a typical computer, only 2 entries (256th and 511st) are actually non-zero, but whatever this is simpler to do.
    // Maybe optimize later if needed.
    for (u64 index = 256; index < 512; index++) {
        table->entries[index] = kernel_page_table->entries[index];
    }
}