#include "author.h"

Author::Author() {}
void Author::setName(const char* n) { name.set(n); }
const char* Author::getName() const { return name.c_str(); }
