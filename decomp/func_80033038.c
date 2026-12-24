/* run_start_curve_wide - When the player in control without the ball starts running from almost standing at a wide angle, he jogs round in the same curve as for a slight angle. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

extern void func_80033AF8(s32, u8, s32, s32, s32, s32, s32);

void func_80033038(s32 arg0, u8 arg1) {
    func_80033AF8(arg0, arg1, 0x71, 0x30, 0x180, 6, 0xFF);
}
