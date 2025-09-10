#include "brk_alloc.h"

static void* brk_base = 0;
static void* brk_top = 0;

void brk_init() {
    if (brk_base) return;
    brk_base = sw_brk(0);
    brk_top = brk_base;
}

void* brk_sbrk(size_t inc) {
    brk_init();
    void* old = brk_top;
    void* nb = (void*)((char*)brk_top + inc);
    void* res = sw_brk(nb);
    if (res == (void*)(-1)) return (void*)(-1);
    brk_top = nb;
    return old;
}

void* brk_alloc(size_t n) {
    if (n == 0) return 0;
    void* p = brk_sbrk(n);
    if (p == (void*)(-1)) return 0;
    return p;
}

void brk_free(void* p) { (void)p; }
