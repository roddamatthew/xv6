#define CLINT_MTIME     (*(volatile unsigned long*)0x0200BFF8)
#define CLINT_MTIMECMP  (*(volatile unsigned long*)0x02004000)
#define TICK_INTERVAL   10000000UL  // 1.0s at 10MHz

void timer_init();