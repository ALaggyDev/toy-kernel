#pragma once
#include "prelude.h"
#include "paging.h"

#define TASK_STATUS_NEW 0
#define TASK_STATUS_OLD 1

typedef struct {
    u64 id;

    u64 status;

    page_table_t* addr_space;

    u64 kstack_end;
    u64 kstack_len;

    u64 krsp;
} task_t;