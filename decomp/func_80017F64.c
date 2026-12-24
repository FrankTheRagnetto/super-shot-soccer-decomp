/* group_get - Gives the record of cup group number n (0-15), or nothing if out of range. */
typedef unsigned int u32; typedef int s32;
typedef struct { char d[0x64]; } E;
extern E D_800F9AF0[]; extern char D_80010020[];
E *func_80017F64(u32 arg0) {
    if (arg0 >= 0x10) {
        return 0;
    }
    return &D_800F9AF0[arg0];
}
/* second function at 80017F98, merged into func_80017F64 by the split */
