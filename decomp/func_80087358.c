/* hud_controlled_players_draw - Draws the name tags of the two players the controllers are moving, at the bottom left and right. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad[0x14]; } Ot14;
extern u8 D_800F0FA7;
extern u8 D_800E974C;
extern u8 D_800E974D;
extern s32 D_800E9628;
extern Ot14 D_800ECDD0[];
s32 func_800886EC(Ot14 *, s32, s32, s32, s32, s32);

void func_80087358(void) {
    s32 pad[2];
    if (D_800F0FA7 == 0) {
        func_800886EC(&D_800ECDD0[D_800E9628], 2, D_800E974C, -0x60, 0x50, 0);
        func_800886EC(&D_800ECDD0[D_800E9628], 2, D_800E974D, 0x60, 0x50, 1);
    } else {
        func_800886EC(&D_800ECDD0[D_800E9628], 2, D_800E974C, 0x60, 0x50, 1);
        func_800886EC(&D_800ECDD0[D_800E9628], 2, D_800E974D, -0x60, 0x50, 0);
    }
}
