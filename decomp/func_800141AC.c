typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800ECE40;
extern s32 D_800F7C34;

void func_800141AC(void) {
    func_80074F7C();
    D_800ECE40 += 1;
    D_800F7C34 += 1;
}
