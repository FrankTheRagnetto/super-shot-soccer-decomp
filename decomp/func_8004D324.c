/* steer_around_player_unused - Unused leftover: would bend a player's run around a standing player found in front of him; nothing in the game calls it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"
typedef struct { u8 pad[0x30]; s32 unk30; u8 pad2[0x100 - 0x34]; } Player;
typedef struct { u16 unk0; u16 pad; s32 unk4; s16 unk8; } Ball;
typedef struct { u8 pad[4]; s16 unk4; u8 pad2[0xB8 - 6]; u32 unkB8; } Obj;
extern Player D_800F7D28[];
extern Ball D_800FC3C8;
s32 ratan2_v4(s32, s32);

void steer_around_player_unused(Obj *arg0) {
    s16 a;

    if (arg0->unkB8 >= 0x240 && D_800F7D28[D_800FC3C8.unk0].unk30 == 0) {
        a = ratan2_v4(0x9C4, D_800FC3C8.unk4);
        if ((s16)(arg0->unk4 - D_800FC3C8.unk8) < 0) {
            arg0->unk4 = D_800FC3C8.unk8 - a;
        } else {
            arg0->unk4 = a + D_800FC3C8.unk8;
        }
    }
}
