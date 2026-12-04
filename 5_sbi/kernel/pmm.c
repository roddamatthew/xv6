#include "kernel/mm.h"

static struct free_page *free_list;

/* Free all the remaining physical memory at page aligned boundaries */
void pmm_init() {
    extern char kernel_end[];
    unsigned long p = ((unsigned long)kernel_end + PAGE_SIZE - 1) & ~(PAGE_SIZE - 1UL);
    for (; p + PAGE_SIZE <= RAM_END; p += PAGE_SIZE)
        free_page((void *)p);
}

/* Append a page to the front of the free list */
void free_page(void *p) {
    struct free_page* f = p;
    f->next = free_list;
    free_list = f;
}

/* Return a page off the front of the free list */
void *alloc_page() {
    struct free_page* f = free_list;
    if (!f) return 0;
    free_list = f->next;
    return f;
}