#include "klibc.h"
#include "limine.h"
#include "prelude.h"

extern volatile struct limine_memmap_request memmap_request;
extern volatile struct limine_hhdm_request hhdm_request;

// Pointer to the current usable memory map entry
static struct limine_memmap_entry** cur_entry = NULL;
// Offset within the current entry
static usize cur_offset = 0;
// Top of the free page stack
static void* free_top = NULL;

// Pseudo-code for a page generator:
//
// generator find_next_page() {
//     cur_entry = memmap_request.response->entries;

//     while (*cur_entry != NULL) {
//         if ((*cur_entry)->type == 0) {
//             cur_offset = 0;

//             while (cur_offset < (*cur_entry)->length) {
//                 void* new_page = (void*)(hhdm_request.response->offset) + (*cur_entry)->base + cur_offset;
//                 cur_offset += PAGE_SIZE;
//                 yield new_page;
//             }
//         }

//         cur_entry++;
//     }
// }

// Allocates a new page from the memory map
static void* find_new_page()
{
    // Initialize cur_entry if it's the first call
    if (cur_entry == NULL) {
        cur_entry = memmap_request.response->entries;
        // Find the first usable entry
        while (*cur_entry != NULL && (*cur_entry)->type != 0)
            cur_entry++;
    }

    while (*cur_entry != NULL) {
        // If there are pages left in this entry
        if (cur_offset < (*cur_entry)->length) {
            void* new_page = (void*)(hhdm_request.response->offset) + (*cur_entry)->base + cur_offset;
            cur_offset += PAGE_SIZE;
            return new_page;
        }
        // Move to next usable entry
        cur_entry++;
        cur_offset = 0;
        while (*cur_entry != NULL && (*cur_entry)->type != 0)
            cur_entry++;
    }

    // No more pages available
    return NULL;
}

void* pmm_malloc()
{
    if (free_top != NULL) {
        void* page = free_top;
        free_top = *(void**)free_top;
        return page;
    }

    return find_new_page();
}

void* pmm_calloc()
{
    void* page = pmm_malloc();
    if (page == NULL)
        return NULL;

    memset(page, 0, PAGE_SIZE);
    return page;
}

void pmm_free(void* page)
{
    *(void**)page = free_top;
    free_top = page;
}