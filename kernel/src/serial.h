#pragma once
#include "prelude.h"

int serial_init(void);
void serial_puts(const char* str);
void serial_printf(const char* fmt, ...);
