#include "arch/riscv.h"
#include "kernel/sched.h"

volatile unsigned long ticks;

void timer_init() {
    CLINT_MTIMECMP = CLINT_MTIME + TICK_INTERVAL;
    csr_set(mie, MIE_MTIE);
    csr_set(mstatus, MSTATUS_MIE);
}