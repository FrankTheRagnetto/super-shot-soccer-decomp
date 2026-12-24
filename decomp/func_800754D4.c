/* text_draw_packed_plain_unused - Would write a ready-made coded text on screen in normal colour, but nothing in the game calls it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"
void func_8007553C(s32, u16, s16, s16, u8, s32, s32, u16 *, u8, u8, u8);

void func_800754D4(s32 arg0, u16 arg1, s16 arg2, s16 arg3, u8 arg4, u16 *arg5) {
    s32 v = *arg5++;
    s32 hi = v >> 9;
    v &= 0x1FF;
    func_8007553C(arg0, arg1, arg2, arg3, arg4, v, hi, arg5, 0x80, 0x80, 0x80);
}
