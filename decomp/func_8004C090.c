/* player_lob_to_point - If the player has the ball he lobs it in an arc onto a spot (a team-mate's position); used at a throw-in when a special move is chosen, to feed the team-mate who performs it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800E9624;
extern u8 D_800F0EE5;
extern u8 D_800F0F42;
extern u8 D_800F7C71;
void func_8004EF9C(s32, u8, s32, s32);
void func_8002E9EC(s32, u8, s32);
s32 func_8007BAB8(s32, u8, s32, s32, s32, s32);

s32 func_8004C090(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 ret;
    u8 t;

    t = D_800F0F42;
    if (t == arg1) {
        D_800F7C71 = t;
        func_8004EF9C(arg0, t, 1, 0);
        D_800F0F42 = 0x17;
        D_800F0EE5 = 0x17;
        D_800E9624 = 4;
        func_8002E9EC(3, t, 0);
        if (arg5 == 0) {
            ret = func_8007BAB8(arg0, t, arg2, arg3, arg4, 0x14);
        }
    }
    return ret;
}
