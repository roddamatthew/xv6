#include "trap.h"
#include "utils.h"

extern void trap_entry(void);

static inline unsigned long read_csr_mcause() {
    unsigned long v;
    asm volatile("csrr %0, mcause" : "=r"(v));
    return v;
}

static inline unsigned long read_csr_mepc() {
    unsigned long v;
    asm volatile("csrr %0, mepc" : "=r"(v));
    return v;
}

static inline unsigned long read_csr_mtval() {
    unsigned long v;
    asm volatile("csrr %0, mtval" : "=r"(v));
    return v;
}

void trap_handler(struct trap_frame* tf) {
    unsigned long cause = read_csr_mcause();
    unsigned long mepc = read_csr_mepc();
    unsigned long mtval = read_csr_mtval();
    int is_interrupt = cause >> 63;
    unsigned long code = cause & ~(1UL << 63);

    if (is_interrupt) {
        switch (code){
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
            PANIC("Illegal instruction!");
        default:
            kprintf("trap_handler got cause=%x mepc=%p mtval=%p\n", 
                (int)code, (int)mepc, (int)mtval);
            PANIC("unimplemented exception handler!");
        }
    }

    return;
}

/* Set the machine trap vector to our handler */
void install_mtvec() {
    asm volatile("csrw mtvec, %0" :: "r"(trap_entry));
}