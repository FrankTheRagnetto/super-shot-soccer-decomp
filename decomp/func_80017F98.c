/* mem_alloc_or_warn_7f98 - Asks for a cleared block of memory and prints a warning if there is none (same piece as L80017F98). */
typedef unsigned int u32; typedef int s32;
typedef struct { char d[0x64]; } E;
extern E D_800F9AF0[]; extern char D_80010020[];
void *calloc(s32, s32); int printf(char *, s32);
/* second function at 80017F98, merged into group_get by the split */
void *mem_alloc_or_warn_7f98(s32 arg0) {
    void *p = calloc(arg0, 1);
    if (p == 0) {
        printf(D_80010020, arg0);
    }
    return p;
}
