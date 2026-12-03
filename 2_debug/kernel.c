#include "utils.h"

extern char bss_start[], bss_end[];

/* Clear .bss so we have zero initialized globals */
void clear_bss(void) {
    for (char *p = bss_start; p < bss_end; p++) *p = 0;
}

/* Kernel's main entry point */
void kmain() {
    clear_bss();
    
    const char* s = "Here's my string!!!\n";
    const char* s1 = 0;
    kprintf("Hello world! and some more: %s, and another %s\n", s, s1);
    kprintf("here's a percent %%\n");
    kprintf("here's some decimals %d, %d\n", 10289319, -1273);
    kprintf("here's a char %d\n", 'A');
    kprintf("here's a hex and a pointer %x, %p, %p\n", 0xdeadbeef, s, s1);

    PANIC("and a test panic for debugging!");
    while(1) {};
}