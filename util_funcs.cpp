#include "util_funcs.h"
#include "brk_alloc.h"

size_t simple_strlen(const char* s) {
    if (!s) return 0;
    size_t i=0; while (s[i]) ++i; return i;
}
void simple_memcpy(char* d, const char* s, size_t n) {
    for (size_t i=0;i<n;i++) d[i]=s[i];
}
char* simple_strdup(const char* s) {
    size_t L = simple_strlen(s);
    char* p = (char*)brk_alloc(L+1);
    if (!p) return 0;
    simple_memcpy(p, s, L);
    p[L]=0;
    return p;
}
int simple_tolower(int c) {
    if (c>='A' && c<='Z') return c - 'A' + 'a';
    return c;
}
int simple_isspace(char c) {
    return c==' '||c=='\n'||c=='\r'||c=='\t'||c=='\v'||c=='\f';
}
int simple_strcmp_ci(const char* a, const char* b) {
    size_t i=0;
    while (a[i] && b[i]) {
        int ca = simple_tolower((int)a[i]);
        int cb = simple_tolower((int)b[i]);
        if (ca != cb) return ca - cb;
        ++i;
    }
    return simple_tolower((int)a[i]) - simple_tolower((int)b[i]);
}
