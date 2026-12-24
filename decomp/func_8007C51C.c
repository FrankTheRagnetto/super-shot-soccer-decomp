/* special_pass_12_launch - Fires the special move "kind 0x12": a fast, flat, almost weightless ball sent ahead of a chosen team-mate toward the goal he attacks. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 pad[0x1704]; s16 f1704; u8 pad2[0x1728 - 0x1706]; s32 f1728; } G;
extern G D_800F7D28;
extern void D_80079C8C();
void sfx_play(s32);
void ball_kick_reset(void);
void special_pass_12_ball_aim(u8, s32);
void task_start(void *, s32);
void ball_set_kicker(u8, s32, s32);

s16 special_pass_12_launch(u8 arg0, u8 arg1, s32 arg2) {
    sfx_play(9);
    ball_kick_reset();
    D_800F7D28.f1728 = 0x28;
    special_pass_12_ball_aim(arg1, arg2);
    task_start(D_80079C8C, 0x27);
    ball_set_kicker(arg0, 0, 0x12);
    return D_800F7D28.f1704;
}
