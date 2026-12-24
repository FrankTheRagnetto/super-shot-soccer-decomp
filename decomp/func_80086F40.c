/* team_name_label_draw - Draws a team's short name label (a 32x12 picture) at a screen spot; used in the match overlay, shootout and result screens. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct Sprt {
    s32 unk0;
    s16 x;          /* 0x04 */
    s16 y;          /* 0x06 */
    s16 w;          /* 0x08 */
    s16 h;          /* 0x0A */
    u8 pad0C[2];
    u8 u;           /* 0x0E */
    u8 v;           /* 0x0F */
    s32 unk10[5];
} Sprt;

typedef struct Ent14 {
    u8 pad[0x14];
} Ent14;

extern Sprt D_800DCEB8;
extern s32 D_800E9628;
extern Ent14 D_800ECDD0[];

void GsSortFastSprite(Sprt *, Ent14 *, s32);


void team_name_label_draw(s32 arg0, s32 arg1, s32 arg2) {
    *(Sprt *)0x1F800000 = D_800DCEB8;
    *(s16 *)0x1F800004 = arg1;
    *(s16 *)0x1F800006 = arg2;
    if (arg0 < 0x20) {
        *(u8 *)0x1F80000E = (arg0 & ~3) * 8;
        *(u8 *)0x1F80000F = (arg0 & 3) * 0xC + 0xC;
    } else {
        *(u8 *)0x1F80000E = (arg0 - 0x1E) << 5;
        *(u8 *)0x1F80000F = 0x3C;
    }
    *(s16 *)0x1F80000A = 0xC;
    *(s16 *)0x1F800008 = 0x20;
    GsSortFastSprite((Sprt *)0x1F800000, &D_800ECDD0[D_800E9628], 3);
}
