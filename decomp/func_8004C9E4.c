/* angle_turn_toward - Turns a direction toward a target by at most a given step. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
u16 angle_diff(s16, s16);
s32 angle_sub_signed(s16, s16);

s16 angle_turn_toward(s16 arg0, s16 arg1, s16 arg2) {
    if ((s16)angle_diff(arg1, arg0) < arg2) {
        arg0 = arg1;
    } else if (angle_sub_signed(arg0, arg1) > 0) {
        arg0 = arg0 - arg2;
    } else {
        arg0 = arg0 + arg2;
    }
    return arg0;
}
