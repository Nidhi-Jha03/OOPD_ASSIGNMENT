#ifndef PUBLICATION_H
#define PUBLICATION_H

#include "mystring.h"
#include "author.h"

#define MAX_BY 48

class Publication {
    MyString title;
    int year;
    Author writers[MAX_BY];
    int wcount;
public:
    Publication();
    void setTitle(const char* t);
    void setYear(int y);
    void addWriter(const char* w);
    const char* getTitle() const;
    int getYear() const;
    int writerCount() const;
    const char* writerName(int i) const;
    bool operator<(const Publication& o) const;
};

#endif
