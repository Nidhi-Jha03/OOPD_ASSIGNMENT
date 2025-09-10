#ifndef BRK_ALLOC_H
#define BRK_ALLOC_H

#include "syscall_wrapper.h"

// minimal placement new so we can construct in allocated memory
inline void* operator new(size_t, void* p) noexcept { return p; }
inline void operator delete(void*, void*) noexcept {}

void brk_init();
void* brk_sbrk(size_t inc);
void* brk_alloc(size_t n);
void brk_free(void* p);

#endif
