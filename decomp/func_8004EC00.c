/* opponents_block_direction - Checks whether any opposing outfield player near the ball stands in the chosen direction, so the computer knows if a pass, run or shot that way is blocked (0 = blocked, -1 = clear). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct { u16 flags; u8 pad[0xFE]; } Obj;

s32 angle_diff(s16, s16);

extern Obj D_800F7D28[];
extern u32 D_800E9780[];
extern s16 D_800F9560[];

s32 opponents_block_direction(u8 arg0, s16 arg1, s16 arg2, u32 arg3) {
    u16 i;
    u16 start;
    s16 lim;

    lim = 0x800 - arg2;
    start = 1;
    if (arg0 < 11) {
        start = 12;
    }
    for (i = start; i < start + 10; i++) {
        if (!(D_800F7D28[i].flags & 0x2000) && D_800E9780[i] < arg3) {
            if (lim < (s16)angle_diff(arg1, D_800F9560[i])) {
                return 0;
            }
        }
    }
    return -1;
}
