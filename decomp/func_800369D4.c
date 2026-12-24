/* player_wait_action_frames - Waits a number of frames, stopping early if the player's action changes. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"
void func_800149AC(s32);

void func_800369D4(u8 *arg0, s32 arg1, u16 arg2) {
    u16 i;

    for (i = 0; i < arg2; i++) {
        if (arg0[2] != arg0[3]) {
            break;
        }
        func_800149AC(1);
    }
}

