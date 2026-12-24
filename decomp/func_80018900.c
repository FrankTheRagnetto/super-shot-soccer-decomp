/* groups_init - Sets up G empty cup groups of T teams each, numbering teams in order and marking every match unplayed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct {
    s32 id;
    s32 a[8];
    u8 b[8][8];
} S80018900;

extern s32 D_800D0838;
extern S80018900 D_800F9AF0[];

s32 groups_init(s32 arg0, s32 arg1) {
    s32 i;
    s32 j;
    s32 k;
    s32 c;

    c = 0;
    D_800D0838 = arg1;
    for (i = 0; i < arg0; i++) {
        D_800F9AF0[i].id = i;
        for (j = 0; j < arg1; j++) {
            D_800F9AF0[i].a[j] = c++;
            for (k = 0; k < arg1; k++) {
                D_800F9AF0[i].b[j][k] = 0xFF;
            }
        }
    }
    return 0;
}

void empty_stub_800189C0(void) {
}

void empty_stub_800189C8(void) {
}
