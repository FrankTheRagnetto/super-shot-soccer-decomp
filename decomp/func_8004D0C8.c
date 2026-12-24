/* ball_deflect_off_player - The ball bounces off a player (a block or a parry) and becomes free; it flies off much harder if that player's team has special kind 0x15 running. */
#include "m2c_macros.h"
typedef unsigned char u8; typedef short s16; typedef int s32;
extern u8 D_800F0EE5;
extern u8 D_800F0F42;
extern u8 D_800F7C71;
extern u8 D_800FC374[][3];
void func_8004EF9C(s32, u8, s32, s32);
void func_8007C89C(s32, s32, s32);
void func_8007C820(s32);
void func_8002E9EC(s32, u8, s32);

void func_8004D0C8(s32 arg0, u8 arg1, s16 arg2, u8 arg3) {
    s32 var_a2;
    s32 t;

    D_800F7C71 = arg1;
    func_8004EF9C(arg0, arg1, 7, 3);
    D_800F0F42 = 0x17;
    D_800F0EE5 = 0x17;
    if (arg3 == 0) {
        var_a2 = 0x14000;
        t = arg1 < 11;
        t ^= 1;
        if (D_800FC374[t][0] == 0x15) {
            var_a2 = 0x32000;
        }
        func_8007C89C(arg2, var_a2, var_a2);
        func_8002E9EC(7, arg1, 0);
    } else {
        func_8007C820(arg2);
        func_8002E9EC(6, arg1, 0);
    }
}
