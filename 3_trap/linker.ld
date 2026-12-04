OUTPUT_ARCH(riscv)
ENTRY(_start)

SECTIONS {
    . = 0x80000000;
    .text   : { *(.text.init) *(.text) }
    .rodata : { *(.rodata*) }
    .data   : { *(.data*) }
    .bss    : {
        bss_start = .;
        *(.bss*) *(COMMON)
        bss_end = .;
    }
    . = ALIGN(16);
    . += 16384;
    stack_top = .;
    kernel_end = .;
}