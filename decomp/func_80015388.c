/* model_load_copies - Loads a 3D model once and puts N copies of it in object slots spaced evenly. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"
extern s32 D_800E9650;
extern u32 D_800E9654;
s32 func_80014B7C(s32, u32, s32);
void func_800152F8(u32, s32);
void func_800137DC(u32);
void func_80074D6C(u32, u32, u32);

void func_80015388(u16 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u32 size;
    u32 base;
    u32 i;

    size = (func_80014B7C(arg0, D_800E9654, D_800E9650) + 3) & ~3;
    base = D_800E9654;
    func_800152F8(base, arg1);
    func_800137DC(size);
    arg1 += arg3;
    for (i = 0; i < arg2 - 1; i++) {
        func_80074D6C(base, D_800E9654, size);
        func_800152F8(D_800E9654, arg1);
        func_800137DC(size);
        arg1 += arg3;
    }
}
