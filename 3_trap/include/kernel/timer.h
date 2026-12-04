#define CLINT_MTIME     (*(volatile unsigned long*)0x0200BFF8)
#define CLINT_MTIMECMP  (*(volatile unsigned long*)0x02004000)
#define TICK_INTERVAL   10000000UL  // 1.0s at 10MHz

#define MSTATUS_MIE     (1UL << 3)  // machine interrupt enable
#define MSTATUS_MPIE    (1UL << 7)  // machine previous interrupt enable
#define MSTATUS_MPP     (3UL << 11) // machine previous privilege enable

#define MIE_MSIE        (1UL << 3)  // machine software interrupt enable
#define MIE_MTIE        (1UL << 7)  // machine timer interrupt enable
#define MIE_MEIE        (1UL << 11) // machine external interrupt enable

#define csr_read(csr)                               \
({                                                  \
    unsigned long __v;                              \
    asm volatile("csrr %0, " #csr : "=r"(__v));     \
    __v;                                            \
})

#define csr_write(csr, val)                         \
({                                                  \
    unsigned long __v = (unsigned long)val;         \
    asm volatile("csrw " #csr ", %0" :: "r"(__v));  \
})

#define csr_set(csr, val)                           \
({                                                  \
    unsigned long __v = (unsigned long)val;         \
    asm volatile("csrs " #csr ", %0" :: "r"(__v));  \
})

#define csr_clear(csr, val)                         \
({                                                  \
    unsigned long __v = (unsigned long)val;         \
    asm volatile("csrc " #csr ", %0" :: "r"(__v));  \
})

volatile unsigned long ticks;

void timer_init() {
    CLINT_MTIMECMP = CLINT_MTIME + TICK_INTERVAL;
    csr_set(mie, MIE_MTIE);
    csr_set()
    asm volatile("csrs mie, %0" :: "r"(1 << 7));        // Enable timer interrupts
    asm volatile("csrs mstatus, %0" :: "r"(1 << 3));    // Enable global interrupts
}