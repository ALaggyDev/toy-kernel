#pragma once
#include "prelude.h"

// Physical Memory Manager (PMM). It is responsible for allocating and freeing physical memory pages (4 KB).

// Allocates a physical page and returns its vitual address. Returns NULL if out of memory.
void* pmm_malloc();
// Allocates a zeroed physical page and returns its vitual address. Returns NULL if out of memory.
void* pmm_calloc();
// Frees a previously allocated physical page.
void pmm_free(void* page);