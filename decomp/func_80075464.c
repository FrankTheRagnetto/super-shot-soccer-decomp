/* text_draw_packed - Writes a ready-made coded text (length and width stored up front) on screen; used for the texts attached to 2D screen objects (menus, captions). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"
void text_draw_glyphs(s32, u16, s16, s16, u8, s32, s32, u16 *, u8, u8, u8);

void text_draw_packed(s32 arg0, u16 arg1, s16 arg2, s16 arg3, u8 arg4, u16 *arg5, u8 arg6, u8 arg7, u8 arg8) {
    s32 v = *arg5++;
    s32 hi = v >> 9;
    v &= 0x1FF;
    text_draw_glyphs(arg0, arg1, arg2, arg3, arg4, v, hi, arg5, arg6, arg7, arg8);
}
