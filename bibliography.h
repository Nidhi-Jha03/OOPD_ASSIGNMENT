#ifndef BIBLIOGRAPHY_H
#define BIBLIOGRAPHY_H

#include "publication.h"

#define MAX_ENTRIES 512

class Bibliography {
    Publication* list[MAX_ENTRIES];
    int count;
public:
    Bibliography();
    ~Bibliography();
    void addPub(Publication* p);
    int size() const;
    Publication* get(int i) const;
    void sort();
};

#endif
