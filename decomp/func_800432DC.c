/* ai_aim_like_pad - Points a computer player's aim as if he pressed one of the 8 d-pad directions, turned with the camera and mirrored for the team playing the other way. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 pad[0x80]; s16 f80; } A;
extern u16 D_800F958C;
s32 player_attack_dir(u8);

void ai_aim_like_pad(A *arg0, u8 arg1, u8 arg2) {
    u32 a = (D_800F958C + (arg2 << 9)) & 0xFFF;
    if (player_attack_dir(arg1) != 0 && a - 1 < 0x7FF) {
        a += 0x800;
    }
    arg0->f80 = a & 0xFFF;
}
