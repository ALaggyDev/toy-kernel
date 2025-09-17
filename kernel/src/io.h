#pragma once
#include <prelude.h>

// Reads a byte from the specified port
u8 inb(u16 port);

// Writes a byte to the specified port
void outb(u16 port, u8 value);

