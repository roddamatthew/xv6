#include "utils.h"
#include "trap.h"

extern char bss_start[], bss_end[];

/* Clear .bss so we have zero initialized globals */
void clear_bss(void) {
    for (char *p = bss_start; p < bss_end; p++) *p = 0;
}

/* Kernel's main entry point */
void kmain() {
    clear_bss();
    install_mtvec();

    asm volatile(".word 0"); // Illegal instruction!

    while(1) {};
}