/* jog_curve_slight - Makes the jogging player in control without the ball curve gently to a slightly different direction. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

extern void run_curve_move(s32, u8, s32, s32, s32, s32, s32);

void jog_curve_slight(s32 arg0, u8 arg1) {
    run_curve_move(arg0, arg1, 0x71, 0x30, 0x180, 6, 0xFF);
}
