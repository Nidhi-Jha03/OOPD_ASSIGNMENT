#include "parser.h"
#include "syscall_wrapper.h"
#include "brk_alloc.h"
#include "util_funcs.h"

static char* read_whole(const char* path, size_t* out_len) {
    int fd = sw_open(path, 0, 0);
    if (fd < 0) return 0;
    size_t cap = 4096;
    char* buf = (char*)brk_alloc(cap+1);
    if (!buf) { sw_close(fd); return 0; }
    size_t used=0;
    for (;;) {
        ssize_t r = sw_read(fd, buf+used, 4096);
        if (r < 0) { sw_close(fd); return 0; }
        if (r == 0) break;
        used += (size_t)r;
        if (used + 4096 + 1 > cap) {
            size_t ncap = cap * 2;
            char* nbuf = (char*)brk_alloc(ncap+1);
            if (!nbuf) { sw_close(fd); return 0; }
            simple_memcpy(nbuf, buf, used);
            buf = nbuf;
            cap = ncap;
        }
    }
    buf[used]=0;
    if (out_len) *out_len = used;
    sw_close(fd);
    return buf;
}

static size_t skip_spaces(const char* s, size_t pos) {
    while (s[pos] && simple_isspace(s[pos])) ++pos;
    return pos;
}

static char* extract_value(const char* s, size_t* pos) {
    size_t p = skip_spaces(s, *pos);
    if (!s[p]) { *pos = p; return 0; }
    if (s[p] == '{' || s[p] == '"') {
        char open = s[p]; ++p;
        size_t st = p; int lvl = (open=='{')?1:0;
        while (s[p]) {
            if (open=='"') { if (s[p]=='"') break; }
            else { if (s[p]=='{') ++lvl; else if (s[p]=='}') { --lvl; if (lvl==0) break; } }
            ++p;
        }
        size_t len = p - st;
        char* out = (char*)brk_alloc(len+1);
        simple_memcpy(out, s+st, len);
        out[len]=0;
        if (s[p]) ++p;
        *pos = p;
        return out;
    } else {
        size_t i = p;
        while (s[i] && s[i] != ',' && s[i] != '\n' && s[i] != '\r') ++i;
        size_t len = i - p;
        char* out = (char*)brk_alloc(len+1);
        simple_memcpy(out, s+p, len);
        out[len]=0;
        *pos = i;
        return out;
    }
}

static char** break_authors(const char* s, int* out_count) {
    int cap = 6;
    char** arr = (char**)brk_alloc(sizeof(char*) * cap);
    int cnt = 0;
    size_t i=0, start=0;
    while (s[i]) {
        if (s[i]==' ' && s[i+1]=='a' && s[i+2]=='n' && s[i+3]=='d' && s[i+4]==' ') {
            size_t len = i - start;
            char* a = (char*)brk_alloc(len+1);
            simple_memcpy(a, s+start, len);
            a[len]=0;
            if (cnt >= cap) {
                char** narr = (char**)brk_alloc(sizeof(char*) * cap * 2);
                for (int k=0;k<cnt;k++) narr[k]=arr[k];
                arr = narr; cap *= 2;
            }
            arr[cnt++] = a;
            i += 5; start = i; continue;
        }
        ++i;
    }
    size_t len = i - start;
    char* a = (char*)brk_alloc(len+1);
    simple_memcpy(a, s+start, len);
    a[len]=0;
    if (cnt >= cap) {
        char** narr = (char**)brk_alloc(sizeof(char*) * cap * 2);
        for (int k=0;k<cnt;k++) narr[k]=arr[k];
        arr = narr; cap *= 2;
    }
    arr[cnt++] = a;
    *out_count = cnt;
    return arr;
}

int parse_file_to_bib(const char* filename, Bibliography& bib) {
    size_t len=0;
    char* txt = read_whole(filename, &len);
    if (!txt) return -1;
    size_t i=0;
    while (txt[i]) {
        if (txt[i]=='@') {
            size_t j = i+1; while (txt[j] && txt[j] != '{' && txt[j] != '\n') ++j;
            if (!txt[j] || txt[j] != '{') { ++i; continue; }
            ++j;
            int lvl = 1; size_t pos=j;
            Publication* p = (Publication*)brk_alloc(sizeof(Publication));
            new (p) Publication();
            char* title = 0; char* year = 0; char* author = 0;
            while (txt[pos] && lvl>0) {
                if (txt[pos]=='{') { ++lvl; ++pos; continue; }
                if (txt[pos]=='}') { --lvl; ++pos; continue; }
                if (!((txt[pos]>='a' && txt[pos]<='z') || (txt[pos]>='A' && txt[pos]<='Z'))) { ++pos; continue; }
                size_t mark = pos;
                char tkn[64]; size_t tb=0;
                while (txt[mark] && txt[mark] != '=' && txt[mark] != ' ' && txt[mark] != '\t' && tb+1<sizeof(tkn)) tkn[tb++]=txt[mark++];
                tkn[tb]=0;
                size_t eq = mark; while (txt[eq] && txt[eq] != '=') ++eq;
                if (!txt[eq] || txt[eq] != '=') { pos = mark; continue; }
                char ltok[64]; size_t li=0;
                while (tkn[li]) { ltok[li] = (char)simple_tolower((int)tkn[li]); ++li; }
                ltok[li]=0;
                size_t after = eq + 1;
                char* val = extract_value(txt, &after);
                if (val) {
                    size_t st=0; while (val[st] && simple_isspace(val[st])) ++st;
                    size_t en = simple_strlen(val); while (en>st && simple_isspace(val[en-1])) val[--en]=0;
                    if (simple_strcmp_ci(ltok, "title") == 0) title = val;
                    else if (simple_strcmp_ci(ltok, "year") == 0) year = val;
                    else if (simple_strcmp_ci(ltok, "author") == 0) author = val;
                    pos = after; continue;
                } else { pos = after; continue; }
            }
            if (title) p->setTitle(title);
            if (year) {
                int y=0; size_t k=0; if (year[0]=='+') ++k;
                for (; year[k]; ++k) { char ch = year[k]; if (ch<'0'||ch>'9') break; y = y*10 + (ch-'0'); }
                p->setYear(y);
            }
            if (author) {
                int ac=0; char** arr = break_authors(author, &ac);
                for (int z=0; z<ac; ++z) p->addWriter(arr[z]);
            }
            bib.addPub(p);
            i = pos;
            continue;
        }
        ++i;
    }
    return 0;
}
