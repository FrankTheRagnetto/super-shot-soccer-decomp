/* goal_net_scale_1_3 - Helper for bending the goal net when the ball hits the top row: the lowest net point sits at one third of the hit height. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
s16 goal_net_scale_1_3(s32 arg0) {
    s16 a = arg0;
    return a / 3;
}
