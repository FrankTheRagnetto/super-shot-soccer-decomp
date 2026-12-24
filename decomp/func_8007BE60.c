/* ball_shoot_penalty - Takes a penalty kick: aims at the chosen part of the goal with speed and height from the power gauge and the player's shooting power. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef unsigned int u32; typedef int s32;
typedef struct { u8 data[0x100]; } Player;
typedef struct {
    Player players[23];
    u8 pad1700[4];
    s16 unk1704;
    u8 pad1706[0x22];
    int unk1728;
    int pad172C;
    int unk1730;
} Game;
extern Game D_800F7D28;
extern u8 D_800F0E96[];
extern int D_800DC438[];
extern s16 D_800DC4B8[];
extern int D_800DCD50[];
extern int D_80079C8C[];
void sfx_play(int);
void match_stats_count_shot(int, u8);
void ball_kick_reset(void);
int penalty_aim_get(Player *, u8);
int shot_power_gauge_get(u8);
int player_shot_power_get(u8);
void ball_set_launch_angle(s16);
void ball_path_refresh(void);
void task_start(void *, int);

void ball_shoot_penalty(u8 arg0) {
    u32 idx;
    s32 k;
    s32 a;
    s16 b;

    sfx_play(0xB);
    if (D_800F0E96[0] < 4) {
        match_stats_count_shot(8, arg0);
    }
    ball_kick_reset();
    D_800F7D28.unk1704 = penalty_aim_get(&D_800F7D28.players[arg0], arg0);
    idx = (u16)shot_power_gauge_get(arg0) * 0x33U >> 7;
    k = player_shot_power_get(arg0);
    a = D_800DC438[idx + 8] * k;
    b = D_800DC4B8[idx + 8] * k;
    a += D_800DC438[idx];
    D_800F7D28.unk1728 = D_800DCD50[0];
    D_800F7D28.unk1730 = a;
    ball_set_launch_angle(b + D_800DC4B8[idx]);
    ball_path_refresh();
    task_start(D_80079C8C, 0x27);
}
