/* pass_into_space_task - Plays a pass when no team-mate is in the chosen direction: the player kicks the ball where he is aiming, then goes back to normal play. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

s32 player_reach_ball_for_kick(void *, u8, s32);
void player_pass_kick_move(void *, u8, s32, s32);
void player_task_restart(u8);

void pass_into_space_task(void *arg0, u8 arg1) {
    if (player_reach_ball_for_kick(arg0, arg1, 0x1210) == 0) {
        player_pass_kick_move(arg0, arg1, 0x1F, M2C_FIELD(arg0, s16 *, 0x80));
    }
    player_task_restart(arg1);
}
