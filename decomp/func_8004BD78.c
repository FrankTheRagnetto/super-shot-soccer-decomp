/* player_kick_ball - If the player has the ball he kicks it away with a plain kick (three kinds) and the ball becomes free; also used for the short throw at a throw-in. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

extern u8 D_800F0F42;
extern u8 D_800F7C71;
extern u8 D_800F0EE5;
extern u8 D_800E9624;

void func_8004EF9C(s32, u8, s32, s32);
void func_8002E9EC(s32, u8, s32);
void func_8007C644(s16, s32, s32);
void func_8007C774(s16, s32);

void func_8004BD78(s32 arg0, u8 arg1, s16 arg2, u16 arg3) {
    u8 cur;

    cur = D_800F0F42;
    if (cur == arg1) {
        D_800F7C71 = cur;
        func_8004EF9C(arg0, cur, 0, 0);
        D_800F0EE5 = D_800F0F42 = 0x17;
        D_800E9624 = 4;
        func_8002E9EC(3, cur, 0);
        switch (arg3) {
        case 0:
            func_8007C644(arg2, 1, 1);
            break;
        case 1:
            func_8007C774(arg2, 1);
            break;
        case 2:
            func_8007C644(arg2, 1, 0);
            break;
        }
    }
}
