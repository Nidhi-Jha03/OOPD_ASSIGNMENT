// syscall_wrapper.cpp  -- tiny raw syscall helpers (x86_64 Linux)
#include "syscall_wrapper.h"

#define NR_READ   0
#define NR_WRITE  1
#define NR_OPEN   2
#define NR_CLOSE  3
#define NR_BRK    12
#define NR_EXIT   60

static long call3(long n, long a1, long a2, long a3) {
    long r;
    asm volatile(
        "mov %1, %%rax\n"
        "mov %2, %%rdi\n"
        "mov %3, %%rsi\n"
        "mov %4, %%rdx\n"
        "syscall\n"
        "mov %%rax, %0\n"
        : "=r"(r)
        : "r"(n), "r"(a1), "r"(a2), "r"(a3)
        : "rax","rdi","rsi","rdx"
    );
    return r;
}
static long call1(long n, long a1) {
    long r;
    asm volatile(
        "mov %1, %%rax\n"
        "mov %2, %%rdi\n"
        "syscall\n"
        "mov %%rax, %0\n"
        : "=r"(r)
        : "r"(n), "r"(a1)
        : "rax","rdi"
    );
    return r;
}

int sw_open(const char* path, int flags, int mode) {
    return (int)call3(NR_OPEN, (long)path, flags, mode);
}
ssize_t sw_read(int fd, void* buf, size_t cnt) {
    return (ssize_t)call3(NR_READ, fd, (long)buf, (long)cnt);
}
ssize_t sw_write(int fd, const void* buf, size_t cnt) {
    return (ssize_t)call3(NR_WRITE, fd, (long)buf, (long)cnt);
}
int sw_close(int fd) {
    return (int)call1(NR_CLOSE, fd);
}
void* sw_brk(void* addr) {
    return (void*)call1(NR_BRK, (long)addr);
}
void sw_exit(int code) {
    call1(NR_EXIT, code);
    for (;;) {}
}
