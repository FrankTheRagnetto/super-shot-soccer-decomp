/* dash_straight - When the player in control without the ball holds dash straight ahead, he sprints that way, leaning to one side if he is running alongside an opponent who has the ball. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

u32 carrier_chase_side(s32 arg0, u8 arg1);
void run_pose_hold_while_dashing(s32 arg0, u8 arg1, s32 arg2, s32 arg3);

void dash_straight(s32 arg0, u8 arg1) {
    u32 temp_v0;

    temp_v0 = carrier_chase_side(arg0, arg1);
    if ((temp_v0 < 2) || (temp_v0 == 4)) {
        run_pose_hold_while_dashing(arg0, arg1, 0x38, 6);
    } else if (temp_v0 == 2) {
        run_pose_hold_while_dashing(arg0, arg1, 0x3A, 6);
    } else {
        run_pose_hold_while_dashing(arg0, arg1, 0x3B, 6);
    }
}
