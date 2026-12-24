/* player_strike_loose_ball_at_goal - When the ball is loose (coming through the air), the player meets it with a strike at goal; also the finishing strike of two special moves. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800F0F42, D_800F7C71, D_800F0EE5;
void ball_touch_record(s32, u8, s32, s32);
void match_event_push(s32, u8, s32);
void ball_strike_loose_at_goal(u8, u8);
void ball_shot_to_goal_centre(u8, s32);

void player_strike_loose_ball_at_goal(s32 arg0, u8 arg1, u8 arg2) {
    if (D_800F0F42 == 0x17) {
        D_800F7C71 = arg1;
        ball_touch_record(arg0, arg1, 5, 0);
        D_800F0F42 = 0x17;
        D_800F0EE5 = 0x17;
        match_event_push(4, arg1, 0);
        if ((s8)arg2 >= 0) {
            ball_strike_loose_at_goal(arg1, arg2);
        } else {
            ball_shot_to_goal_centre(arg1, arg2 - 0x80);
        }
    }
}
