/* ball_shoot_charged - Takes a normal shot: the fuller the power gauge and the better the player's shooting, the faster the ball, with the height set by the distance to goal; outside the attacking half it is just a fixed kick. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct {
    u16 flags;
    u8 pad0[2];
    s16 h4;
    u8 pad1[0x22];
    s32 v28;
    u8 pad2[4];
    s32 v30;
    u8 pad3[0xCC];
} Obj;

extern Obj D_800F7D28[];
extern s16 D_800DC410[];
extern s32 D_800DCD50;
extern u8 D_80079C8C[];

void sfx_play();
void ball_kick_reset();
int shot_direction_recheck();
int shot_power_gauge_get();
int player_shot_power_get();
int obj_in_attacking_half();
void crowd_react_shot();
void match_stats_count_shot();
int dist2_to_attacked_goal();
int SquareRoot0_v3();
int rand_below(u8);
void ball_set_launch_angle();
void ball_path_refresh();
int task_start();

void ball_shoot_charged(u8 arg0) {
    s32 k;
    s32 n;
    s32 spd;
    s32 a;
    s32 d;
    s16 v;

    sfx_play(0xB);
    ball_kick_reset();
    D_800F7D28[23].h4 = shot_direction_recheck(arg0);
    k = (shot_power_gauge_get(arg0) * 0xFF) >> 8;
    n = player_shot_power_get(arg0);
    if (n >= 0x10) {
        n = 0xF;
    }
    if (obj_in_attacking_half(&D_800F7D28[arg0], arg0) == 0) {
        crowd_react_shot();
        match_stats_count_shot(8, arg0);
        spd = (k << 12) + 0x78000;
        a = spd + 0xBAE;
        spd = a + k * 25;
        spd = spd + (n << 10);
        d = SquareRoot0_v3(dist2_to_attacked_goal(&D_800F7D28[23], arg0)) << 12;
        if (d < 0x555553) {
            d = 0x555553;
        }
        if (d > 0xFFFFFA) {
            d = 0xFF2587;
        }
        v = (D_800DC410[(d - 0x555553) / 0x88888] * k << 12) >> 16;
        if (k == 0xF) {
            v = v - (n >> 2);
        }
        v = v + rand_below(0xF - n);
    } else {
        spd = 0x64000;
        v = 0x1DD;
    }
    D_800F7D28[23].v30 = spd;
    D_800F7D28[23].v28 = D_800DCD50;
    ball_set_launch_angle(v);
    ball_path_refresh();
    task_start(D_80079C8C, 0x27);
}
