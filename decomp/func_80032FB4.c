/* run_start_straight - When the player in control without the ball starts running from almost standing straight ahead, he sets off at a jog that way. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

extern void func_80033D94(s32, u8, s32, s32, s32, s32, s32);

void func_80032FB4(u8 *arg0, u8 arg1) {
    func_80033D94((s32)arg0, arg1, *(s16 *)(arg0 + 0x80), 0x30, 0x180, 4, 0xFF);
}
