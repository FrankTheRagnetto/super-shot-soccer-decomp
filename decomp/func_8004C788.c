/* player_first_time_kick - When the ball arrives loose, the player hits it first time: a pass to a team-mate or a kick into space. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

extern u8 D_800F0EE5;
extern u8 D_800F0F42;
extern u8 D_800F7C71;

void func_8004EF9C(s32, u8, s32, s32);
void func_8002E9EC(s32, u8, u8);
void func_8007C2E8(u8, s32);
void func_8007C5C8(u8, s32, s32, s32);
void func_8007C644(s16, s32, s32);
void func_8007C6F8(s16, u8);

void func_8004C788(s32 arg0, u8 arg1, u8 arg2, s16 arg3, u8 arg4) {
    u8 temp;

    temp = D_800F0F42;
    if (temp == 0x17) {
        D_800F7C71 = arg1;
        func_8004EF9C(arg0, arg1, 3, 0);
        D_800F0EE5 = D_800F0F42 = temp;
        if (arg2 < 0x17) {
            func_8002E9EC(1, arg1, arg2);
            if (arg4 == 0) {
                func_8007C2E8(arg2, 0);
            } else {
                func_8007C5C8(arg2, 0, 0, 1);
            }
        } else {
            func_8002E9EC(3, arg1, 0);
            if (arg4 == 0) {
                func_8007C644(arg3, 8, 1);
            } else {
                func_8007C6F8(arg3, arg4);
            }
        }
    }
}
