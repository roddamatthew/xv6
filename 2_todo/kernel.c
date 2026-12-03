#include "utils.h"

void kmain() {
    const char* s = "Here's my string!!!\n";
    const char* s1 = 0;
    kprintf("Hello world! and some more: %s, and another %s\n", s, s1);
    kprintf("here's a percent %%\n");
    kprintf("here's some decimals %d, %d\n", 10289319, -1273);
    kprintf("here's a char %d\n", 'A');
    kprintf("here's a hex and a pointer %x, %p, %p", 0xdeadbeef, s, s1);

    while(1) {};
}