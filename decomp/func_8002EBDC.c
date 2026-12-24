/* ball_foot_holder_set - Makes a player's foot the ball's tracked point: with an odd flag it only watches for the ball touching the foot (sliding tackle, goalkeeper dive), with an even flag the ball would be stuck to the foot. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#include "m2c_macros.h"
extern u8 D_800F0FAD;
extern u8 D_800F0FAC;
void ball_start_still(s32);
void ball_foot_holder_set(s32 arg0, u8 arg1) {
    D_800F0FAD = arg0;
    D_800F0FAC = arg1;
    if (!(arg1 & 1)) {
        ball_start_still(3);
    }
}
