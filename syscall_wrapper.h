#ifndef SYSCALL_WRAPPER_H
#define SYSCALL_WRAPPER_H

typedef unsigned long size_t;
typedef long ssize_t;
typedef long long ll;

int sw_open(const char* path, int flags, int mode);
ssize_t sw_read(int fd, void* buf, size_t cnt);
ssize_t sw_write(int fd, const void* buf, size_t cnt);
int sw_close(int fd);
void* sw_brk(void* addr);
void sw_exit(int code);

#endif
