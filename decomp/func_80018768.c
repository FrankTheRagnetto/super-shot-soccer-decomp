/* group_get_result - Tells how many points team A got against team B (0xFF = not played). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
#include "m2c_macros.h"
typedef struct {
    s32 unk0;
    s32 ids[8];
    u8 tbl[8][8];
} Tbl;
extern s32 D_800D0838;
Tbl *group_find_team(s32);

s32 group_get_result(s32 arg0, s32 arg1) {
    Tbl *t;
    s32 i;
    s32 a;
    s32 b;

    t = group_find_team(arg0);
    b = -1;
    if (t == NULL) {
        return -2;
    }
    a = -1;
    for (i = 0; i < D_800D0838; i++) {
        if (t->ids[i] == arg0) {
            a = i;
        }
        if (t->ids[i] == arg1) {
            b = i;
        }
    }
    if (b >= 0 && a >= 0) {
        return t->tbl[a][b];
    }
    return -3;
}

