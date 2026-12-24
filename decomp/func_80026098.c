/* ball_in_attacked_box - Tells whether the ball is inside the penalty area that a player's team attacks. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u8 pad[0x1718]; s32 y; s32 x; } S7D28;
extern S7D28 D_800F7D28;

typedef struct { s32 used; u8 pad[0xFC]; } S7D58;
extern S7D58 D_800F7D58[];

s32 player_attack_dir(u16);

s32 ball_in_attacked_box(u16 arg0) {
    if ((u32)(D_800F7D28.x + 0xB83C0F) <= 0x170781E) {
        if (player_attack_dir(arg0) == 0) {
            if (D_800F7D28.y < -0x12147A9) {
                return 1;
            }
        } else if (D_800F7D28.y > 0x12147A9) {
            return 1;
        }
    }
    return 0;
}

u16 players_moving_count(void) {
    u16 n;
    u16 i;

    n = 0;
    for (i = 0; i < 0x16; i++) {
        if (D_800F7D58[i].used != 0) {
            n++;
        }
    }
    return n;
}
