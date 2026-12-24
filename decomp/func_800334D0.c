/* sprint_curve_wide - Makes the sprinting player in control without the ball curve to a quite different direction, with the same curve as the slight one. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

extern void run_curve_move(s32, u8, s32, s32, s32, s32, s32);

void sprint_curve_wide(s32 arg0, u8 arg1) {
    run_curve_move(arg0, arg1, 0xE3, 0x34, 0x180, 6, 0xFF);
}
