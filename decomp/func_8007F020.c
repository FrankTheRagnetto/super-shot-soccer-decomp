/* goal_net_mix_left_2_3 - Helper for bulging the goal net: the point two thirds of the way from the net's -488 edge to the given spot. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#include "m2c_macros.h"
s16 goal_net_mix_left_2_3(s16 arg0) {
    s16 t = arg0 + 0x1E8;
    t = t / 3;
    return arg0 - t;
}
