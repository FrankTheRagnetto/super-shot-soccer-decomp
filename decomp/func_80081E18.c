/* keeper_wait_move_start - Lets the goalkeeper finish the start of a positioning move, giving up (returns -1) if the chosen move changes, his state changes or he must react to the ball. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

s32 player_aim_waypoint(void *, u8, s32);
s32 keeper_watch_and_react(void *, u8, s32);
u16 keeper_position_move_pick(void *, u8, s32, s32);

s32 keeper_wait_move_start(u8 *arg0, u8 arg1, u8 arg2, u16 arg3, s16 arg4) {
    u16 i;

    for (i = 0; i < arg2; i++) {
        if (keeper_watch_and_react(arg0, arg1, 1) == 1) {
            return -1;
        }
    }
    while (!(arg0[0x70] & 0x80)) {
        if (keeper_position_move_pick(arg0, arg1, player_aim_waypoint(arg0, arg1, 0), arg4) != arg3) {
            return -1;
        }
        if (arg0[2] != arg0[3]) {
            return -1;
        }
        if (keeper_watch_and_react(arg0, arg1, 1) == 1) {
            return -1;
        }
    }
    return 0;
}
