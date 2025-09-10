#include "publication.h"
#include "util_funcs.h"

Publication::Publication(): title(), year(0), wcount(0) {}
void Publication::setTitle(const char* t) { title.set(t); }
void Publication::setYear(int y) { year = y; }
void Publication::addWriter(const char* w) { if (wcount>=MAX_BY) return; writers[wcount].setName(w); ++wcount; }
const char* Publication::getTitle() const { return title.c_str(); }
int Publication::getYear() const { return year; }
int Publication::writerCount() const { return wcount; }
const char* Publication::writerName(int i) const { if (i<0||i>=wcount) return ""; return writers[i].getName(); }
bool Publication::operator<(const Publication& o) const {
    if (year != o.year) return year > o.year;
    const char* a = getTitle(); const char* b = o.getTitle();
    for (int i=0;i<32;i++) {
        if (!a[i] && !b[i]) return false;
        if (!a[i]) return true;
        if (!b[i]) return false;
        int ca = simple_tolower(a[i]); int cb = simple_tolower(b[i]);
        if (ca != cb) return ca < cb;
    }
    return false;
}
