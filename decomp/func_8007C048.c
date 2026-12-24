/* ball_shoot_power_curve_a - Shoots the ball with one of 8 power levels from the charge bar, adds the shooter's own bend and arms the after-touch so the player can still curve it with the d-pad. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u8 pad0[4];
    s16 angle;      /* 0x04 */
    u8 pad6[0x22];
    s32 unk28;      /* 0x28 */
    u8 pad2C[4];
    s32 unk30;      /* 0x30 */
    u8 pad34[0x38];
    u16 unk6C;      /* 0x6C */
    u8 pad6E[0x92];
} Obj;

typedef struct {
    s32 unk0;
    u32 unk4;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    s16 unkE;
} State;

extern Obj D_800F7D28[];
extern s16 D_800DCC54[];
extern s32 D_800DCC14[];
extern s32 D_800DCD58;
extern State D_801029C8;
extern u16 D_800F0E98[];
extern void D_80079C8C(void);

void sfx_play(s32);
void ball_kick_reset(void);
void ball_set_launch_angle(s32);
void ball_path_refresh(void);
s32 player_shot_curve_get(u8);
s16 div_or_zero(s32, u32);
void task_start(void *, s32);

void ball_shoot_power_curve_a(u8 arg0, s16 arg1, u16 arg2) {
    u16 t;

    sfx_play(10);
    arg2 >>= 1;
    ball_kick_reset();
    D_800F7D28[23].angle = arg1;
    if (arg2 >= 8) {
        arg2 = 7;
    }
    D_800F7D28[23].unk28 = D_800DCD58;
    D_800F7D28[23].unk30 = D_800DCC14[arg2];
    ball_set_launch_angle(D_800DCC54[arg2]);
    ball_path_refresh();
    D_801029C8.unk0 = 1;
    t = D_800F0E98[D_801029C8.unkA];
    D_801029C8.unk4 = D_800F7D28[23].unk6C >> 1;
    D_801029C8.unkC = t;
    D_801029C8.unkE = div_or_zero(player_shot_curve_get(arg0), D_801029C8.unk4);
    task_start(D_80079C8C, 0x27);
}
