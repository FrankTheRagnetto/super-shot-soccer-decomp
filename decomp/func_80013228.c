/* frame_clear_bg - Each frame tells the drawing system to wipe the screen with the background colour; during a match the colour is the sky or the ground colour depending on where the horizon falls. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"
typedef struct { u8 pad[0x14]; } OT14;
void GsSortClear_v4(u8, u8, u8, OT14 *);
extern u8 D_800E9610;
extern s8 D_800F77AA;
extern u8 D_800FBE00[];
extern u8 D_800FBDE8[];
extern u8 D_800F790A[];
extern s32 D_800E9628;
extern OT14 D_800F78E0[];
extern u8 D_800E977E;

void frame_clear_bg(void) {
    if (D_800E9610 != 0) {
        if (D_800E9610 == 2) {
            if (D_800F77AA == 1) {
                GsSortClear_v4(D_800FBE00[0], D_800FBE00[1], D_800FBE00[2], &D_800F78E0[D_800E9628]);
            } else {
                GsSortClear_v4(D_800FBDE8[0], D_800FBDE8[1], D_800FBDE8[2], &D_800F78E0[D_800E9628]);
            }
        } else {
            GsSortClear_v4(D_800F790A[0], D_800F790A[1], D_800F790A[2], &D_800F78E0[D_800E9628]);
        }
    }
    D_800E9610 = D_800E977E;
}
