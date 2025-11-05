#pragma once
#include "prelude.h"

// Page allocator using buddy allocation

#define MAX_ORDER 10
#define SIZE_OF_MAX_ORDER (PAGE_SIZE << MAX_ORDER)

void* alloc_pages(usize order);
void free_pages(void* page, usize order);

static inline void* alloc_page()
{
    return alloc_pages(0);
}

static inline void free_page(void* page)
{
    free_pages(page, 0);
}
