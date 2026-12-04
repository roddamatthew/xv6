#include "kernel/trap.h"
#include "kernel/sched.h"
#include "kernel/mm.h"
#include "kernel/utils.h"

extern char bss_start[], bss_end[];

/* Clear .bss so we have zero initialized globals */
void clear_bss(void) {
    for (char *p = bss_start; p < bss_end; p++) *p = 0;
}

/* Kernel's main entry point */
void kmain() {
    clear_bss();
    install_mtvec();
    timer_init();
    pmm_init();

    // Make a system call
    asm volatile("li a7, 42");
    asm volatile("ecall");
    
    // Try to execute an illegal instruction!
    // asm volatile(".word 0");

    while(1) {};
}