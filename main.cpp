#include "syscall_wrapper.h"
#include "brk_alloc.h"
#include "bibliography.h"
#include "parser.h"

extern "C" int main(int argc, char** argv) {
    brk_init();
    if (argc < 2) {
        const char* u = "Usage: ./bibparser_custom <file.bib>\n";
        sw_write(1, u, 31);
        return 1;
    }
    Bibliography bib;
    for (int i=1;i<argc;i++) {
        sw_write(1, "Parsing file: ", 14);
        const char* nm = argv[i];
        size_t ln = 0; while (nm[ln]) ++ln;
        sw_write(1, nm, ln);
        sw_write(1, "\n", 1);
        parse_file_to_bib(argv[i], bib);
    }
    bib.sort();
    int n = bib.size();
    char buf[32]; int bp=0;
    if (n==0) buf[bp++]='0';
    else { int tmp[16]; int tp=0; int x=n; while (x>0) { tmp[tp++]=x%10; x/=10; } for (int k=tp-1;k>=0;--k) buf[bp++]= '0' + tmp[k]; }
    buf[bp]=0;
    sw_write(1, "Total: ", 7);
    sw_write(1, buf, bp);
    sw_write(1, "\n", 1);
    for (int i=0;i<n;i++) {
        Publication* p = bib.get(i);
        if (!p) continue;
        sw_write(1, "- ", 2);
        const char* t = p->getTitle();
        size_t lt=0; while (t[lt]) ++lt;
        sw_write(1, t, lt);
        sw_write(1, " (", 2);
        int y = p->getYear();
        char yb[8]; int yp=0;
        if (y==0) yb[yp++]='0'; else { int rv[8]; int rp=0; int xx=y; while (xx>0){ rv[rp++]=xx%10; xx/=10; } for (int k=rp-1;k>=0;--k) yb[yp++]= '0'+rv[k]; }
        sw_write(1, yb, yp);
        sw_write(1, ")\n", 2);
        int wc = p->writerCount();
        for (int j=0;j<wc;j++) {
            sw_write(1, "   * ", 5);
            const char* w = p->writerName(j);
            size_t lw=0; while (w[lw]) ++lw;
            sw_write(1, w, lw);
            sw_write(1, "\n", 1);
        }
    }
    return 0;
}
