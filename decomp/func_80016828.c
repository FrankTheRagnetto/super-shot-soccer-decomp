/* bracket_markers_close_in - Animation step of the bracket: slides the markers of the teams that won sideways towards each other, 2 pixels a frame, while the player's marker keeps blinking. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

void func_80096474(s32, s32, s32 *);
void func_80096438(s32, s32, s32 *);
void func_80016A44(void);
void func_800149AC(s32);

void func_80016828(s32 arg0, s32 arg1, s8 *arg2, s32 arg3) {
    s32 sp10[2];
    s32 n;
    s32 i;
    s32 j;

    n = arg0 >> 1;
    for (i = 0; i < n; i++) {
        for (j = 0; j < arg1; j++) {
            if (arg2[j] > 0) {
                func_80096474(arg2[j], 0, sp10);
                if (j & arg3) {
                    sp10[0] -= 0x2000;
                } else {
                    sp10[0] += 0x2000;
                }
                func_80096438(arg2[j], 0, sp10);
            }
        }
        func_80016A44();
        func_800149AC(1);
    }
}
