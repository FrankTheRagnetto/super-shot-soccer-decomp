/* player_shoot - The player shoots at goal in one of seven ways, including special shots 6 (bouncing) and 0x1D (dead straight); way 0x12 is the strike of a ball in the air and works even if nobody owns it. (name and description are a best reading, not yet confirmed) */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;

extern u8 D_800F0F42;
extern u8 D_800F0EE5;
extern u8 D_800F7C71;
extern u8 D_800E9624;
extern void func_8004EF9C(s32, u8, s32, s32);
extern void func_8002E9EC(s32, u8, s32);
extern void func_8007A490(u8, s32);
extern void func_8007A748(u8);
extern void func_8007A8A0(u8, s16);
extern void func_8007AA78(u8, s16);
extern void func_8007AC64(u8);
extern void func_8007AB80(u8);
extern void func_8008EE90(void);

void func_8004C26C(s32 arg0, u8 player, s16 arg2, u16 kind)
{
    if (D_800F0F42 == player || kind == 0x12) {
        D_800F7C71 = player;
        func_8004EF9C(arg0, player, 2, 0);
        D_800F0EE5 = D_800F0F42 = 0x17;
        D_800E9624 = 4;
        func_8002E9EC(4, player, 0);
        switch (kind) {
        case 0:
            func_8007A490(player, 0);
            break;
        case 1:
            func_8007A748(player);
            break;
        case 2:
            func_8007A8A0(player, arg2);
            break;
        case 7:
            func_8007AA78(player, arg2);
            break;
        case 0x1D:
            func_8007AC64(player);
            break;
        case 6:
            func_8007AB80(player);
            break;
        case 0x12:
            func_8007A8A0(player, arg2);
            break;
        }
        func_8008EE90();
    }
}
