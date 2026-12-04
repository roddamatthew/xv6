#include "arch/riscv.h"
#include "kernel/utils.h"
#include "kernel/trap.h"
#include "kernel/sched.h"

extern void trap_entry(void);
extern volatile unsigned long ticks;

static void pprint_trap_frame(struct trap_frame* tf) {
    const char* regs[] = {
        "zero", "ra", "sp", "gp", "tp", "t0", "t1", "t2", "fp", "s1", "a0", "a1", "a2",
        "a3", "a4", "a5", "a6", "a7", "s2", "s3", "s4", "s5", "s6", "s7", "s8", "s9",
        "s10", "s11", "t3", "t4", "t5", "t6" 
    };

    for (int i = 0; i < ARRAY_SIZE(regs); i++) {
        kprintf("x%d:\t%s\t= %p\n", i, regs[i], tf->regs[i]);
    }
}

void trap_handler(struct trap_frame* tf) {
    unsigned long cause = csr_read(mcause);
    unsigned long mepc = csr_read(mepc);
    unsigned long mtval = csr_read(mtval);
    int is_interrupt = cause >> 63;
    unsigned long code = cause & ~(1UL << 63);

    if (is_interrupt) {
        switch (code){
        case 7:
            ticks++;
            CLINT_MTIMECMP = CLINT_MTIME + TICK_INTERVAL;
            kprintf("tick fired: %d\n", ticks);
            break;
        default:
            PANIC("unimplemented interrupt handler!");
        }
    } else {
        switch (code){
        case 11:
            kprintf("ecall: a7=%d\n", (int)tf->regs[17]);
            asm volatile("csrw mepc, %0" :: "r"(mepc + 4)); // Advance mepc past the call
            break;
        case 2:
            // TODO; add a crash dump?
            pprint_trap_frame(tf);
            kprintf("trap_handler got cause=%x mepc=%p mtval=%p\n", 
                (int)code, (int)mepc, (int)mtval);
            PANIC("Illegal instruction!");
        default:
            kprintf("trap_handler got cause=%x mepc=%p mtval=%p\n", 
                (int)code, (int)mepc, (int)mtval);
            pprint_trap_frame(tf);
            PANIC("unimplemented exception handler!");
        }
    }

    return;
}

/* Set the machine trap vector to our handler */
void install_mtvec() {
    asm volatile("csrw mtvec, %0" :: "r"(trap_entry));
}