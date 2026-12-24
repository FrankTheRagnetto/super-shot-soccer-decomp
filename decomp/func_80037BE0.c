/* move_anim_until_class_changes - Lets a player's movement animation play to the end, but if his distance/angle situation to his target changes or he gets a new action, switches him to a given animation and reports it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

void func_800149AC(s32);
s32 func_8004B55C(u8 *);
u16 func_80036AC0(u8 *, u8, s32, s16);
s32 func_8004E038(u8 *, s32);
void func_8001C3B0(u8 *, u8, u16, s32, s32, s32);

s32 func_80037BE0(u8 *arg0, u8 arg1, u8 arg2, u16 arg3, s16 arg4, u16 arg5) {
    s32 ret;

    ret = 0;
    func_800149AC(arg2);
    while (!(arg0[0x70] & 0x80)) {
        if (func_80036AC0(arg0, arg1, func_8004B55C(arg0), arg4) != arg3) {
            ret = -1;
            break;
        }
        if (arg0[2] != arg0[3]) {
            ret = -1;
            break;
        }
        func_800149AC(1);
    }
    if (ret == -1) {
        func_8001C3B0(arg0, arg1, arg5, 0x159, 0xE3, func_8004E038(arg0, 0));
    }
    return ret;
}
