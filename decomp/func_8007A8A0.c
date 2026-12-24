/* special_shot_curve - Fires the curling shot (special shot kinds 2 and 18, and the volley of a ball in the air): the ball flies to the goal in an arc that bends sideways by the amount given, with gentle lift. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u8 D_800F9428[];
extern s32 D_801029C8[];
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

void special_shot_curve(s32 arg0, s16 arg1)
{
    s32 a;
    u32 r;
    s32 sp;
    s32 d;
    u8 *p;
    u8 id;

    id = arg0;
    match_stats_count_shot(8, id);
    ball_kick_reset();
    ball_set_kicker(id, 0, 2);
    a = angle_from_attacked_goal(D_800F9428, id);
    r = SquareRoot0_v3(dist2_to_attacked_goal(D_800F9428, id)) << 12;
    if (r > 0x155554F) {
        r = 0x155554F;
    }
    if (r < 0xAAAAA7) {
        r = 0xAAAAA7;
    }
    sp = fixed_div(r + 0x1766000, 0x44000);
    p = D_800F9428 - 0x1700;
    *(s32 *)(p + 0x1730) = sp;
    *(s32 *)(p + 0x1724) = fixed_mul(sp, 0x700);
    *(s32 *)(p + 0x1728) = 0x4000;
    *(s32 *)(p + 0x178C) = *(s32 *)(p + 0x1718) - fixed_mul(rsin(a), r);
    *(s32 *)(p + 0x1790) = *(s32 *)(p + 0x171C) - fixed_mul(rcos_v3(a), r);
    d = fixed_div(fixed_mul(r, 0x1199), sp) >> 12;
    *(s16 *)(p + 0x176C) = d;
    *(s16 *)(p + 0x1704) = (a + arg1 / 2) & 0xFFF;
    if (d == 0) {
        d = 1;
    }
    *(s16 *)(p + 0x1706) = -(arg1 / d);
    D_801029C8[0] = 0;
    D_801029C8[1] = d;
    ball_path_refresh();
    task_start(&D_80079C8C, 0x27);
}
