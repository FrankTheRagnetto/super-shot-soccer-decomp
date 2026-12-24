/* wait_action_change - Waits up to a number of frames for the player to be given a new action; says yes if it came. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"
void task_sleep(s32);
s32 player_action_changed(u8 *);

s32 wait_action_change(u8 *arg0, s32 arg1, u16 arg2) {
    u16 i;

    for (i = 0; i < arg2; i++) {
        if (player_action_changed(arg0) == 1) {
            return 1;
        }
        task_sleep(1);
    }
    return 0;
}
