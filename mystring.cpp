#include "mystring.h"
#include "brk_alloc.h"

MyString::MyString(): data(0), len(0) {}
MyString::MyString(const char* s): data(0), len(0) { set(s); }
void MyString::set(const char* s) {
    if (!s) s = "";
    size_t L = simple_strlen(s);
    char* mem = (char*)brk_alloc(L+1);
    if (!mem) return;
    simple_memcpy(mem, s, L);
    mem[L]=0;
    data = mem;
    len = L;
}
const char* MyString::c_str() const { return data ? data : ""; }
size_t MyString::length() const { return len; }
