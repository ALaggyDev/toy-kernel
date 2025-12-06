#pragma once
#include "prelude.h"

typedef u64 page_entry_t; // Page Table Entry

typedef __attribute__((aligned(PAGE_SIZE))) struct {
    page_entry_t entries[512];
} page_table_t;

page_entry_t construct_pe_t(u64 paddr, u64 flags, bool execute_disable);
page_table_t* alloc_empty_page_table();
void page_table_set_entry(page_table_t* table, u64 addr_space_vaddr, u64 page_vaddr, u64 flags, bool execute_disable);
void page_table_set_entries(page_table_t* table, u64 addr_space_vaddr, u64 page_vaddr, u64 page_num, u64 flags, bool execute_disable);
void page_table_map_kernel_pages(page_table_t* table);