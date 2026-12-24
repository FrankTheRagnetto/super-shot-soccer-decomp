/* ball_set_lift_fraction - Sets the ball's upward push for only part of its flight time while still landing at the target height; nothing in the game calls it (leftover). (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"
typedef struct {
    u8 pad0[0x20];
    s32 unk20;
    s32 unk24;
    s32 unk28;
    u8 pad2C[0x6C - 0x2C];
    u16 unk6C;
    u8 pad6E[0x94 - 0x6E];
    s32 unk94;
    u8 pad98[0x100 - 0x98];
} Player;
extern Player D_800F7D28[];
s32 div_or_zero(s32, u16);

void ball_set_lift_fraction(s32 arg0) {
    s32 v;
    s32 d;

    v = (s32)(D_800F7D28[0x17].unk6C * arg0) >> 9;
    if (v == 0) {
        v = 1;
    }
    D_800F7D28[0x17].unk24 = D_800F7D28[0x17].unk28 * v;
    d = D_800F7D28[0x17].unk20 - D_800F7D28[0x17].unk94;
    if (d != 0) {
        if (d > 0) {
            D_800F7D28[0x17].unk24 -= div_or_zero(d, D_800F7D28[0x17].unk6C);
        } else {
            D_800F7D28[0x17].unk24 += div_or_zero(-d, D_800F7D28[0x17].unk6C);
        }
    }
}
