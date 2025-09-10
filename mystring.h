#ifndef MYSTRING_H
#define MYSTRING_H

#include "util_funcs.h"

class MyString {
    char* data;
    size_t len;
public:
    MyString();
    MyString(const char* s);
    void set(const char* s);
    const char* c_str() const;
    size_t length() const;
};

#endif
