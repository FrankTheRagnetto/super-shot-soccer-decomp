/* special_shot_f01_lob - Fires the special shot of family 1: a high lob towards the goal the kicker attacks, longer the farther away he is. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u8 D_800F9428[];
extern s32 D_80079C8C;
void match_stats_count_shot(s32, u8);
void ball_kick_reset(void);
void ball_set_kicker(u8, s32, s32);
s32 angle_from_attacked_goal(u8 *, u8);
s32 dist2_to_attacked_goal(u8 *, u8);
s32 SquareRoot0_v3(s32);
s32 fixed_div(s32, s32);
s32 fixed_mul(s32, s32);
s32 rsin(s32);
s32 rcos_v3(s32);
void ball_path_refresh(void);
void task_start(s32 *, s32);

void special_shot_f01_lob(s32 arg0)
{
    s32 a;
    u32 r;
    s32 sp;
    u8 *p;
    u8 id;

    id = arg0;
    match_stats_count_shot(8, id);
    ball_kick_reset();
    ball_set_kicker(id, 0, 1);
    a = angle_from_attacked_goal(D_800F9428, id);
    r = SquareRoot0_v3(dist2_to_attacked_goal(D_800F9428, id)) << 12;
    if (r > 0x155554F) {
        r = 0x155554F;
    }
    if (r < 0xAAAAA7) {
        r = 0xAAAAA7;
    }
    sp = fixed_div(r + 0x10CC000, 0x41000);
    p = D_800F9428 - 0x1700;
    *(s16 *)(p + 0x1704) = a;
    *(s32 *)(p + 0x1730) = sp;
    *(s32 *)(p + 0x1724) = sp;
    *(s32 *)(p + 0x1728) = 0x8000;
    *(s32 *)(p + 0x178C) = *(s32 *)(p + 0x1718) - fixed_mul(rsin(a), r);
    *(s32 *)(p + 0x1790) = *(s32 *)(p + 0x171C) - fixed_mul(rcos_v3(a), r);
    *(s16 *)(p + 0x176C) = fixed_div(r, sp) >> 12;
    ball_path_refresh();
    task_start(&D_80079C8C, 0x27);
}
