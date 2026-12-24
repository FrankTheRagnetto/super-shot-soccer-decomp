/* special_shot_f1D_straight - Fires the special shot of family 0x1D: a very fast dead-straight ball at the middle of the goal, with no arc and no gravity. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80079C8C;
extern u8 D_800F9428[];
void match_stats_count_shot(s32, u8);
void ball_kick_reset(void);
void ball_set_kicker(u8, s32, s32);
s32 player_attack_dir(u8);
s32 obj_dist_to_point(u8 *, s32, s32);
s32 angle_from_point(u8 *, s32, s32);
s32 fixed_div(s32, s32);
void ball_path_refresh(void);
void task_start(s32 *, s32);

void special_shot_f1D_straight(s32 arg0) {
    s32 a;
    s32 v;
    u8 *p;
    s32 mode;
    u8 id;

    id = arg0;
    match_stats_count_shot(8, id);
    mode = 0x01C00000;
    ball_kick_reset();
    ball_set_kicker(id, 4, 0x1D);
    if (player_attack_dir(id) == 0) {
        mode = 0xFE400000;
    }
    a = obj_dist_to_point(D_800F9428, mode, NULL);
    p = D_800F9428 - 0x1700;
    *(s16 *)(p + 0x1704) = angle_from_point(D_800F9428, mode, NULL);
    *(s32 *)(p + 0x1730) = 0x96000;
    v = fixed_div(a, 0x96000) >> 0xC;
    *(s32 *)(p + 0x1728) = 0;
    *(s32 *)(p + 0x1724) = 0;
    *(s32 *)(p + 0x178C) = mode;
    *(s32 *)(p + 0x1790) = 0;
    *(s32 *)(p + 0x1794) = 0;
    *(s16 *)(p + 0x176C) = v;
    ball_path_refresh();
    task_start(&D_80079C8C, 0x27);
}
