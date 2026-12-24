/* ball_kick_long_or_throw - Sends the ball away with a charged long kick or a throw-in: along the given direction with strength from the charge and the player's passing power, or, with no direction chosen, to a picked team-mate or spot. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct {
    u16 flags;
    u8 pad0[2];
    s16 h4;
    u8 pad1[0x1E];
    s32 v24;
    s32 v28;
    u8 pad2[4];
    s32 v30;
    u8 pad3[0x38];
    u16 h6c;
    u8 pad4[0x92];
} Obj;

typedef struct {
    s32 a;
    s32 b;
} Pair;

extern Obj D_800F7D28[];
extern s32 D_800DCB58[];
extern s16 D_800DCB98[];
extern s32 D_800DCD40;
extern s32 D_800DCD48;
extern u8 D_80079C8C[];

void sfx_play();
void ball_kick_reset();
int player_pass_power_get();
void ball_set_launch_angle();
void kick_target_in_box_pick();
int angle_from_point();
int obj_dist_to_point();
int div_or_zero();
void ball_landing_point_set();
void ball_path_refresh();
int task_start();

void ball_kick_long_or_throw(void *arg0, u8 arg1, s16 arg2, u16 arg3, s32 arg4) {
    u32 n = arg3;
    s32 r;
    s32 v;
    s32 a, b;
    Pair pos;

    if (arg4 == 1) {
        sfx_play(0xA);
    }
    ball_kick_reset();
    D_800F7D28[23].h4 = arg2;
    n >>= 1;
    if (n > 7) {
        n = 7;
    }
    if (arg4 == 1) {
        if (n >= 5) {
            n = 4;
        }
        arg2 &= 0xFFF;
    }
    if (!(arg2 & 0x8000)) {
        v = player_pass_power_get(arg1);
        a = D_800DCB58[n + 8] * v;
        b = D_800DCB98[n + 8] * v;
        D_800F7D28[23].v28 = D_800DCD40;
        a += D_800DCB58[n];
        b += D_800DCB98[n];
        D_800F7D28[23].v30 = a;
        ball_set_launch_angle((s16)b);
    } else {
        kick_target_in_box_pick(&pos, arg0, arg1);
        D_800F7D28[23].h4 = angle_from_point(arg0, pos.a, pos.b);
        D_800F7D28[23].v28 = D_800DCD48;
        r = obj_dist_to_point(arg0, pos.a, pos.b);
        D_800F7D28[23].v30 = (r + 0x258000) / 72;
        D_800F7D28[23].h6c = div_or_zero(r, D_800F7D28[23].v30);
        n = D_800F7D28[23].h6c >> 1;
        if (n == 0) {
            n = 1;
        }
        D_800F7D28[23].v24 = D_800F7D28[23].v28 * n;
        ball_landing_point_set();
    }
    ball_path_refresh();
    task_start(D_80079C8C, 0x27);
}
