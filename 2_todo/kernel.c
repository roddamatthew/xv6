#define UART0 0x10000000L

static void putc(char c) {
    *(volatile unsigned char*)UART0 = c;
}

static void puts(const char* s) {
    while (*s) putc(*s++);
}

void kmain() {
    puts("Hello world!\n");
    while(1) {};
}