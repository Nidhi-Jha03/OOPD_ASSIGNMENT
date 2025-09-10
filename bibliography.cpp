#include "bibliography.h"
#include "brk_alloc.h"

Bibliography::Bibliography(): count(0) {}
Bibliography::~Bibliography() {
    for (int i=0;i<count;i++) {
        if (list[i]) list[i]->~Publication();
    }
}
void Bibliography::addPub(Publication* p) { if (count<MAX_ENTRIES) list[count++]=p; }
int Bibliography::size() const { return count; }
Publication* Bibliography::get(int i) const { if (i<0||i>=count) return 0; return list[i]; }
void Bibliography::sort() {
    for (int i=1;i<count;i++) {
        Publication* key = list[i];
        int j = i-1;
        while (j>=0 && (*key) < (*list[j])) { list[j+1] = list[j]; j--; }
        list[j+1] = key;
    }
}
