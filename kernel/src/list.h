#pragma once
#include "prelude.h"

// Double-linked list

typedef struct list_head {
    struct list_head* next;
    struct list_head* prev;
} list_head_t;

// Returns whether the list is empty.
static inline bool list_is_empty(list_head_t* head)
{
    return head->next == NULL;
}

// Add a new entry after the specified head.
static inline void list_add(list_head_t* new_entry, list_head_t* head)
{
    new_entry->next = head->next;
    new_entry->prev = head;
    if (head->next)
        head->next->prev = new_entry;
    head->next = new_entry;
}

// Delete an entry from the list.
static inline void list_del(list_head_t* entry)
{
    if (entry->next)
        entry->next->prev = entry->prev;
    if (entry->prev)
        entry->prev->next = entry->next;
    entry->next = NULL;
    entry->prev = NULL;
}