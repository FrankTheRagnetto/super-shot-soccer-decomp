/* fade_clear - Removes any fade at once (screen fully visible). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#include "m2c_macros.h"
#define NULL 0
extern u8 D_801165CC;
extern s32 D_801165D0;
extern s32 D_801165DC;
extern s32 D_801165C8;
extern s32 D_801165B8;
void func_8009688C(void) {
    D_801165CC = 0;
    D_801165D0 = 0;
}
void func_800968A0(s32 n, s32 target) {
    target <<= 12;
    D_801165DC = target;
    D_801165C8 = (target - D_801165D0) / n;
    if (target < D_801165D0) {
        D_801165CC = 1;
    } else {
        D_801165CC = 0xFF;
    }
    D_801165B8 = 0x60000000;
}
