/* receiver_run_heading - Guesses which way a pass receiver will run: at the goal he attacks when he is already near it, otherwise straight up the pitch. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"
typedef struct {
    u8 pad0[0x18];
    s32 unk18;
    u8 pad1C[0x100 - 0x1C];
} Player;
extern Player D_800F7D28[];
s32 player_attack_dir(u8);
s32 angle_from_point(void *, s32, s32);

s32 receiver_run_heading(u8 arg0) {
    s32 x = D_800F7D28[arg0].unk18;
    s32 r;

    if (player_attack_dir(arg0) == 0) {
        if (x < -0x14CCCC7) {
            r = angle_from_point(&D_800F7D28[0x17], -0x1C00000, 0);
        } else {
            r = 0x400;
        }
    } else if (x > 0x14CCCC7) {
        r = angle_from_point(&D_800F7D28[0x17], 0x1C00000, 0);
    } else {
        r = 0xC00;
    }
    return r;
}
