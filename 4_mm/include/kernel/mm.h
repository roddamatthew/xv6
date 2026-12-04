#define PAGE_SIZE   4096
#define RAM_END     0x88000000UL

struct free_page {
    struct free_page *next;
};

void pmm_init();
void free_page(void *p);
void *alloc_page();