#ifndef AUTHOR_H
#define AUTHOR_H

#include "mystring.h"

class Author {
    MyString name;
public:
    Author();
    void setName(const char* n);
    const char* getName() const;
};

#endif
