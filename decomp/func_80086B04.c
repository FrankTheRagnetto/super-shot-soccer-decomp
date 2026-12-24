/* match_clock_tick - Moves the match clock forward while the ball is in play, fills the special-shot gauges, and tells whether the half still has time left. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

extern s8 D_800FC1DE;
extern u8 D_800ECDF8;
extern u16 D_800F7C38;
extern u16 D_800E977C;
extern u16 D_800F0FAE;
extern u8 D_800F0E96;
extern u16 D_800F1012;
void special_gauge_fill(void);

s32 match_clock_tick(void) {
    s32 lim;

    if (D_800FC1DE == 0 && D_800ECDF8 == 1) {
        D_800F7C38 += D_800E977C;
        if (D_800F7C38 > 0x1E00) {
            D_800F7C38 -= 0x1E00;
            D_800F0FAE++;
            if ((D_800F0FAE & 0xFF) == 0x3C) {
                D_800F0FAE = (D_800F0FAE + 0x100) & 0xFF00;
            }
        }
        special_gauge_fill();
        if (D_800F0FAE >= 0x2800) {
            special_gauge_fill();
        }
    }
    if (D_800F0E96 < 2) {
        lim = 0x2D00;
    } else {
        lim = 0xF00;
    }
    return D_800F0FAE < lim + D_800F1012;
}
