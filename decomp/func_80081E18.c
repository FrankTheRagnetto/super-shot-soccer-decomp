/* keeper_wait_move_start - Lets the goalkeeper finish the start of a positioning move, giving up (returns -1) if the chosen move changes, his state changes or he must react to the ball. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

s32 func_800380E8(void *, u8, s32);
s32 func_800824B8(void *, u8, s32);
u16 func_800818E0(void *, u8, s32, s32);

s32 func_80081E18(u8 *arg0, u8 arg1, u8 arg2, u16 arg3, s16 arg4) {
    u16 i;

    for (i = 0; i < arg2; i++) {
        if (func_800824B8(arg0, arg1, 1) == 1) {
            return -1;
        }
    }
    while (!(arg0[0x70] & 0x80)) {
        if (func_800818E0(arg0, arg1, func_800380E8(arg0, arg1, 0), arg4) != arg3) {
            return -1;
        }
        if (arg0[2] != arg0[3]) {
            return -1;
        }
        if (func_800824B8(arg0, arg1, 1) == 1) {
            return -1;
        }
    }
    return 0;
}
