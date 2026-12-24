/* goal_net_mix_right_2_3 - Helper for bending the goal net when the ball hits near one side: puts a net point two thirds of the way from the right side net toward the hit spot. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#include "m2c_macros.h"
#define NULL 0
s16 goal_net_mix_right_2_3(s16 arg0) {
    s16 t = 0x1E8 - arg0;
    t = t / 3;
    t = t * 2;
    return 0x1E8 - t;
}
