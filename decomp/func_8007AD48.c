/* ball_shoot_with_stats - Shoots the ball in a given direction with speed and lift set by his team's build-up counter and his shooting power, plus his personal curve. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; u8 pad06[0x28 - 0x06];
    s32 gravity; s32 unk2C; s32 speed; u8 pad34[0x6C - 0x34];
    u16 unk6C; u8 pad6E[0x100 - 0x6E];
} Obj;
typedef struct { s32 unk0; u32 unk4; s32 unk8; s16 unkC; s16 unkE; } Shot;
extern Obj D_800F7D28[24];
extern s16 D_800DC538[];
extern s32 D_800DC4F8[];
extern s32 D_800DCD4C;
extern Shot D_801029C8;
extern void D_80079C8C(void);
extern void sfx_play(s32);
extern void crowd_react_shot(void);
extern void match_stats_count_shot(s32, u8);
extern void ball_kick_reset(void);
extern s32 shot_power_gauge_get(u8);
extern s32 player_shot_power_get(u8);
extern s32 shot_top_level_speed_bonus(s32, u32, s32);
extern void ball_set_launch_angle(s16);
extern s32 player_shot_curve_get(u8);
extern s16 div_or_zero(s32, u32);
extern void ball_path_refresh(void);
extern void task_start(void *, s32);

void ball_shoot_with_stats(u8 arg0, s16 arg1) {
    u32 idx;
    u32 k;
    s32 a;
    s32 b;
    u32 j;

    sfx_play(0xB);
    crowd_react_shot();
    match_stats_count_shot(8, arg0);
    ball_kick_reset();
    D_800F7D28[23].heading = arg1 & 0xFFF;
    idx = (u16)shot_power_gauge_get(arg0) * 0x33U >> 7;
    j = idx + 8;
    k = (u16)player_shot_power_get(arg0);
    a = D_800DC538[j] * k;
    b = D_800DC4F8[j] * k;
    D_800F7D28[23].gravity = D_800DCD4C;
    b += D_800DC4F8[idx];
    a += D_800DC538[idx];
    D_800F7D28[23].speed = shot_top_level_speed_bonus(b, idx, 0xA000);
    ball_set_launch_angle((s16)a);
    D_801029C8.unk0 = 1;
    D_801029C8.unk4 = D_800F7D28[23].unk6C >> 1;
    D_801029C8.unkE = div_or_zero(player_shot_curve_get(arg0), D_801029C8.unk4);
    ball_path_refresh();
    task_start(D_80079C8C, 0x27);
}
