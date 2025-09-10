#ifndef UTIL_FUNCS_H
#define UTIL_FUNCS_H

typedef unsigned long size_t;

size_t simple_strlen(const char* s);
void simple_memcpy(char* d, const char* s, size_t n);
char* simple_strdup(const char* s);
int simple_tolower(int c);
int simple_isspace(char c);
int simple_strcmp_ci(const char* a, const char* b);

#endif
