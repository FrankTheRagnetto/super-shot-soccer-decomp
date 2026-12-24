/* text_draw_name10 - Writes a name of up to 10 letters (player or team name) on screen with a given colour. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct {
    u16 w;
    u16 a;
    u16 b;
} Glyph;

extern Glyph D_800DF9A8[];

void text_draw_glyphs(void *, u16, s16, s16, s32, s32, s32, u16 *, u8, u8, u8);

void text_draw_name10(void *arg0, u16 arg1, s16 arg2, s16 arg3, u8 *str, u8 arg5, u8 arg6, u8 arg7) {
    u16 *buf;
    s32 i;
    s32 n;
    s32 width;
    u8 c;

    buf = (u16 *)0x1F800300;
    for (i = 9; i > 0; i--) {
        if (str[i] != 0) {
            break;
        }
    }
    n = i + 1;
    width = 0;
    for (i = 0; i < n; i++) {
        c = *str++;
        width += D_800DF9A8[c].w;
        *buf++ = c | 0x2000;
    }
    text_draw_glyphs(arg0, arg1, arg2, arg3, 1, width, n, (u16 *)0x1F800300, arg5, arg6, arg7);
}
