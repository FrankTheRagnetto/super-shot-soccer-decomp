/* anim_wait_while_steady - Waits for a stopping animation to finish but gives up early if the player turns too far, his run/sprint input changes or he gets a new action. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"
typedef struct {
    u8 pad0[2];
    u8 u2;
    u8 u3;
    u8 pad4[0x6C];
    u8 u70;
    u8 pad71[0xF];
    s16 s80;
    u8 pad82[0x47];
    u8 uC9;
} Obj;
u8 func_8001C828(Obj *);
s32 func_8004CB38(s16, s16);
void func_800149AC(s32);

s32 func_80033A28(Obj *arg0, s32 arg1, u8 arg2) {
    s16 start;
    u8 n;
    u8 i;

    start = arg0->s80;
    n = func_8001C828(arg0);
    for (i = 0; i < n; i++) {
        if ((s16)func_8004CB38(arg0->s80, start) >= 0x1C8) {
            return -1;
        }
        if (arg2 != arg0->uC9) {
            return -1;
        }
        if (arg0->u2 != arg0->u3) {
            return -1;
        }
        if (arg0->u70 & 0x80) {
            return 0;
        }
        func_800149AC(1);
    }
    return 0;
}
