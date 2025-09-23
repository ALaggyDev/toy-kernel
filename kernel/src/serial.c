#include "io.h"
#include "prelude.h"
#include "klibc.h"
#include <stdarg.h>

#define PORT 0x3f8 // COM1

int serial_init()
{
    outb(PORT + 1, 0x00); // Disable all interrupts
    outb(PORT + 3, 0x80); // Enable DLAB (set baud rate divisor)
    outb(PORT + 0, 0x03); // Set divisor to 3 (lo byte) 38400 baud
    outb(PORT + 1, 0x00); //                  (hi byte)
    outb(PORT + 3, 0x03); // 8 bits, no parity, one stop bit
    outb(PORT + 2, 0xC7); // Enable FIFO, clear them, with 14-byte threshold
    outb(PORT + 4, 0x0B); // IRQs enabled, RTS/DSR set
    outb(PORT + 4, 0x1E); // Set in loopback mode, test the serial chip
    outb(PORT + 0, 0xAE); // Test serial chip (send byte 0xAE and check if serial returns same byte)

    // Check if serial is faulty (i.e: not same byte as sent)
    if (inb(PORT + 0) != 0xAE) {
        return 1;
    }

    // If serial is not faulty set it in normal operation mode
    // (not-loopback with IRQs enabled and OUT#1 and OUT#2 bits enabled)
    outb(PORT + 4, 0x0F);
    return 0;
}

static int serial_received()
{
    return inb(PORT + 5) & 1;
}

static char serial_read()
{
    while (serial_received() == 0)
        ;

    return inb(PORT);
}

static int serial_can_write()
{
    return inb(PORT + 5) & 0x20;
}

static void serial_write(char a)
{
    while (serial_can_write() == 0)
        ;

    outb(PORT, a);
}

void serial_puts(const char* str)
{
    while (*str) {
        if (*str == '\n') {
            serial_write('\r');
        }
        serial_write(*str++);
    }
}

void serial_printf(const char* fmt, ...)
{
    // Minimal implementation of printf for serial output
    va_list args;
    va_start(args, fmt);

    for (const char* p = fmt; *p != '\0'; p++) {
        if (*p == '%') {
            if (*++p == '\0') {
                serial_write('%');
                break;
            }

            if (*p == '%') {
                serial_write('%');
            } else if (*p == 'c') {
                char c = (char)va_arg(args, int);
                serial_write(c);
            } else if (*p == 's') {
                const char* s = va_arg(args, const char*);
                serial_puts(s);
            } else if (*p == 'd') {
                int num = va_arg(args, int);
                char buffer[12]; // Enough for 32-bit int
                itoa(num, buffer, 10);
                serial_puts(buffer);
            } else if (*p == 'x') {
                int num = va_arg(args, int);
                char buffer[9]; // Enough for 32-bit hex
                itoa(num, buffer, 16);
                serial_puts(buffer);
            } else if (*p == 'p') {
                void* ptr = va_arg(args, void*);
                char buffer[17];
                // TODO: Fix this! This should be unsigned!
                ltoa((u64)ptr, buffer, 16);
                serial_puts("0x");
                serial_puts(buffer);
            }
             else {
                serial_write('%');
                serial_write(*p);
            }
        } else {
            if (*p == '\n')
                serial_write('\r');
            serial_write(*p);
        }
    }

    va_end(args);
}