#include "page_allocator.h"
#include "bitmap.h"
#include "list.h"

typedef struct {
    list_head_t free_list;
    bitmap_t bitmap;
} bucket_t;

typedef struct {
    void* mem;
    u64 len;
    u64 used;
    bucket_t buckets[MAX_ORDER + 1];
} area_t;

static area_t area;

// Get bit index for bitmap
static inline u64 bit_idx(void* page, u64 order) {
    return ((u64)page - (u64)area.mem) >> (order + 12 + 1);
}

void page_allocator_init(void* mem, u64 len)
{
    if (len < 2 * SIZE_OF_MAX_ORDER) {
        printk("Page allocator: Not enough memory to initialize buddy allocator!\n");
        return;
    }

    len = PREV_ALIGN(len, SIZE_OF_MAX_ORDER);

    // Take some memory in the front for the bitmaps
    void* ptr = mem;
    for (u64 order = 0; order < MAX_ORDER; order++) {
        u64 num_blocks = len >> (order + 12 + 1);
        u64 bitmap_size = (num_blocks + 7) / 8;

        area.buckets[order].bitmap.buf = (u8*)ptr;
        ptr += bitmap_size;
    }

    ptr = (void*)NEXT_ALIGN((u64)ptr, SIZE_OF_MAX_ORDER);
    len -= (u64)ptr - (u64)mem;

    area.mem = ptr;
    area.len = len;
}

void* alloc_pages(u64 order)
{
    bucket_t* bucket = &area.buckets[order];

    // Search for a free block
    if (!list_is_empty(&bucket->free_list)) {
        void* page = bucket->free_list.next;
        list_del((list_head_t*)page);

        // Toggle the bitmap
        if (order != MAX_ORDER) {
            bitmap_xor_bit(bucket->bitmap, bit_idx(page, order));
        }

        return page;
    } else if (order == MAX_ORDER) {
        if (area.used + SIZE_OF_MAX_ORDER > area.len) {
            return NULL;
        }
        void* page = area.mem + area.used;
        area.used += SIZE_OF_MAX_ORDER;

        return page;
    } else {
        // Otherwise, we need to split a bigger block
        void* buddies = alloc_pages(order + 1);
        if (!buddies) return NULL;

        usize half_size = PAGE_SIZE << order;
        void* buddy = buddies + half_size;

        // Add buddy to the free list
        list_add((list_head_t*) buddy, &bucket->free_list);

        // Toggle the bitmap for the lower order bucket
        bitmap_xor_bit(bucket->bitmap, bit_idx(buddies, order));

        return buddies;
    }
}

void free_pages(void* page, u64 order)
{
    if (order == MAX_ORDER) {
        // Just add to free list
        list_add((list_head_t*)page, &area.buckets[order].free_list);
        return;
    }

    bitmap_xor_bit(area.buckets[order].bitmap, bit_idx(page, order));

    if (bitmap_get_bit(area.buckets[order].bitmap, bit_idx(page, order))) {
        // Buddy is not freed

        list_add((list_head_t*)page, &area.buckets[order].free_list);
    } else {
        // Buddy is freed

        // Calculate buddy address
        void* buddy = (void*)((u64)page ^ (PAGE_SIZE << order));

        // Remove buddy from free list
        list_del((list_head_t*)buddy);

        // Coalesce buddies
        void* merged = (void*)PREV_ALIGN((u64)page, PAGE_SIZE << (order + 1));
        free_pages(merged, order + 1);
    }
}