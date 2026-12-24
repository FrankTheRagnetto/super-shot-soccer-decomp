/* sprint_curve_wide - Makes the sprinting player in control without the ball curve to a quite different direction, with the same curve as the slight one. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

extern void func_80033AF8(s32, u8, s32, s32, s32, s32, s32);

void func_800334D0(s32 arg0, u8 arg1) {
    func_80033AF8(arg0, arg1, 0xE3, 0x34, 0x180, 6, 0xFF);
}
