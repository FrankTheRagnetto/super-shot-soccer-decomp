/* text_draw - Writes a line of text (up to 128 letters) on screen at a chosen place and colour; the base of the game's menu and message writing. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct { u8 pad[0x14]; } Obj14;

extern u8 D_800DB1E4[];
extern s32 D_800E9628;
extern Obj14 D_800ECDD0[];
extern s32 D_800F7C74;

void text_draw_glyphs(Obj14 *, s32, s32, s32, s32, s32, s32, u16 *, s32, s32, s32);

void text_draw(s16 arg0, s16 arg1, u8 *arg2, u8 arg3, u8 arg4, u8 arg5) {
    u16 *p;
    s32 n;
    u16 hi;
    u8 c;

    p = (u16 *)0x1F800300;
    hi = 0x1000;
    if (D_800F7C74 == 0) {
        hi = 0x2000;
    }
    n = 0;
    c = *arg2++;
    if (c != 0) {
        do {
            n++;
            *p++ = D_800DB1E4[c] | hi;
            if (n >= 0x80) {
                break;
            }
            c = *arg2++;
        } while (c != 0);
    }
    if (n > 0) {
        text_draw_glyphs(&D_800ECDD0[D_800E9628], 1, arg0, arg1, 0, 0, n, (u16 *)0x1F800300, arg3, arg4, arg5);
    }
}
