typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"
typedef struct { u16 a; u16 pad[2]; u16 d; } S;
extern s16 D_800F0E98[];
extern u16 D_800F958C;

s32 func_8004B7E8(s32 arg0) {
    S *p = (S *)arg0;
    arg0 = D_800F0E98[p->a & 3];
    if (arg0 >= 0) {
        arg0 = (arg0 + D_800F958C) & 0xFFF;
    } else {
        arg0 = p->d & 0xFFF;
    }
    return arg0;
}
