/* special_shot_f06_bounce - Fires the special shot of family 6 at the middle of the goal: a fairly slow, high, heavy ball that bounces several times on its way in. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct {
    u8 pad0[0x1700];
    u8 x1700[4];
    s16 x1704;
    u8 pad1[0x1724 - 0x1706];
    s32 x1724;
    s32 x1728;
    u8 pad2[0x1730 - 0x172C];
    s32 x1730;
    u8 pad3[0x176C - 0x1734];
    s16 x176C;
    u8 pad4[0x178C - 0x176E];
    s32 x178C;
    s32 x1790;
    s32 x1794;
} D_800F7D28_t;

extern D_800F7D28_t D_800F7D28;
extern s32 D_80079C8C;
void match_stats_count_shot(s32, u8);
void ball_kick_reset(void);
void ball_set_kicker(u8, s32, s32);
s32 player_attack_dir(u8);
s16 angle_from_point(void *, s32, s32);
void fixed_div(s32, s32);
s32 div_or_zero(s32, s32);
void ball_path_refresh(void);
void task_start(void *, s32);

void special_shot_f06_bounce(s32 arg0) {
    u8 temp_s0;
    s32 var_s1;
    s32 var_s2;

    temp_s0 = arg0;
    match_stats_count_shot(8, temp_s0);
    var_s1 = 0x01C00000;
    ball_kick_reset();
    ball_set_kicker(temp_s0, 4, 6);
    if (player_attack_dir(temp_s0) == 0) {
        var_s1 = 0xFE400000;
    }
    D_800F7D28.x1704 = angle_from_point(D_800F7D28.x1700, var_s1, 0);
    D_800F7D28.x1730 = 0x40000;
    D_800F7D28.x1724 = 0x1E000;
    D_800F7D28.x1728 = 0x3000;
    D_800F7D28.x178C = var_s1;
    D_800F7D28.x1790 = 0;
    D_800F7D28.x1794 = 0;
    fixed_div(var_s2, 0x40000);
    D_800F7D28.x176C = div_or_zero(D_800F7D28.x1724, D_800F7D28.x1728) * 2;
    ball_path_refresh();
    task_start(&D_80079C8C, 0x27);
}
