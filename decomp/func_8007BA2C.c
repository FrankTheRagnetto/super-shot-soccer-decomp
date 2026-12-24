/* pass_heading_or_cross - Gives the direction a player passes: when he is far up the pitch it becomes a cross into the penalty area (marked with a flag), otherwise his stick or computer aim. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#include "m2c_macros.h"
#define NULL 0
s32 player_past_attack_line(s32, u8);
s32 kick_direction_from_input(s32, u8, s32);
s32 player_attack_dir(u8);
s32 angle_from_point(s32, s32, s32);
s16 pass_heading_or_cross(s32 arg0, u8 arg1) {
    s32 r;
    s32 f;
    s32 pad[2];
    if (player_past_attack_line(arg0, arg1) == -1) {
        r = kick_direction_from_input(arg0, arg1, 0);
        f = 0;
    } else {
        r = angle_from_point(arg0, player_attack_dir(arg1) == 0 ? 0xFE8F5C2C : 0x0170A3D4, 0);
        f = -0x8000;
    }
    return r | f;
}
