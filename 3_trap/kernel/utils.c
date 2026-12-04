#include <stdarg.h>
#include "arch/riscv.h"
#include "kernel/utils.h"

static void putc(char c) {
    *(volatile unsigned char*)UART0 = c;
}

static void puts(const char* s) {
    while (*s) putc(*s++);
}

static void print_uint(unsigned long v, int base) {
    char buf[64];
    int i = 0;

    if (!v) {
        putc('0');
        return;
    }

    while(v) {
        buf[i++] = "0123456789abcdef"[v % base];
        v /= base;
    }
    
    while(i) putc(buf[--i]);
}

/* Supports %s, %c, %d, %x, %p format specifiers */
void kprintf(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);

    for (; *fmt; fmt++) {
        if (*fmt != '%') {
            putc(*fmt);
            continue;
        }

        fmt++; // Advance past the '%'
        switch(*fmt) {
        case 0:
            puts("[!] missing format specifier\n");
            va_end(ap);
            return;
        case 's': {
            const char *s = va_arg(ap, const char*);
            if (s) puts(s);
            else puts("(null)");
            break;
        }
        case 'c': 
            putc((char)va_arg(ap, int));
            break;
        case 'd': {
            long v = va_arg(ap, int);
            if (v < 0) {
                putc('-');
                v = -v;
            }
            print_uint((unsigned long)v, 10);
            break;
        }
        case 'x':
            print_uint(va_arg(ap, unsigned int), 16);
            break;
        case 'p': {
            void *ptr = va_arg(ap, void*);
            if (ptr) {
                puts("0x");
                print_uint((unsigned long)ptr, 16);
            } else puts("(null)");
            break;
        }
        case '%':
            putc('%');
            break;
        default:
            puts("[!] unsupported format specifier: %%");
            putc(*fmt);
            putc('\n');
            break;
        }
    }

    va_end(ap);
}

__attribute__((noreturn))
void panic(const char* msg, const char* file, int line) {
    kprintf("*** KERNEL PANIC %s (%s:%d) ***\n", msg, file, line);
    
    csr_write(mie, 0);
    while(1) {
        asm volatile("wfi");
    }
}