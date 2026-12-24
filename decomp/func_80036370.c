/* player_stagger_ball_poked - When a sliding tackle pokes the ball cleanly off a player's feet, the player who had it staggers to a stop for a moment, then plays normally again. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800E9658;

void player_stagger_ball_poked(void *arg0, s32 arg1) {
    s32 temp_s1;
    u16 temp_v1;

    temp_s1 = arg1 & 0xFF;
    M2C_FIELD(arg0, s8 *, 0xBD) = (s8) (D_800E9658 & 3);
    if (M2C_FIELD(arg0, s32 *, 0x30) > 0x14000) {
        M2C_FIELD(arg0, s32 *, 0x30) = 0x14000;
    }
    temp_v1 = M2C_FIELD(arg0, u16 *, 0xA);
    M2C_FIELD(arg0, u16 *, 4) = temp_v1;
    M2C_FIELD(arg0, u16 *, 6) = temp_v1;
    player_anim_start_turned(arg0, temp_s1, 0xEC, 0x100, 0xE3, 0);
    task_sleep(0xA);
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) -((s32) M2C_FIELD(arg0, s32 *, 0x30) / anim_frames_left(arg0));
    anim_wait_end(arg0);
    player_task_restart(temp_s1);
}
