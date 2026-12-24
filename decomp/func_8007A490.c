/* ball_shot_to_goal_centre - Fires a shot at the middle of the goal the kicker attacks: a normal shot whose lift depends on the distance to the goal and to the goalkeeper, a flat ground shot, or a slower rising shot, and counts it in the shot statistics. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
extern s32 D_80079C8C;
extern u8 D_800F9428[];
typedef struct Obj {
    u8  pad00[0x24];
    s32 vz; s32 gravity; s32 unk2C; s32 speed;
    u8  pad34[0x6C - 0x34];
    s16 unk6C; s16 pad6E;
    u8  pad70[0x8C - 0x70];
    s32 unk8C; s32 unk90; s32 unk94;
    u8  pad98[0x100 - 0x98];
} Obj;
extern Obj D_800F7D28[24];
void task_start(int, int);
u8 player_attack_dir(short);
void ball_path_refresh(void);
s16 angle_from_point(void *, s32, s32);
s32 obj_dist2_to_point(void *, s32, s32);
s32 dist2_between_objects(void *, u8);
void ball_set_kicker(u8, s8, s8);
void ball_kick_reset(void);
void match_stats_count_shot(s32, u8);
s32 SquareRoot0_v3(s32);
s32 fixed_div(s32, s32);

void ball_shot_to_goal_centre(u8 arg0, s32 arg1) {
    u8 *p;
    s32 mode;
    u32 d;
    u32 r;
    u32 a;
    s32 k;
    s32 sp;
    s32 t;
    s16 h;

    match_stats_count_shot(8, arg0);
    mode = 0x01C00000;
    ball_kick_reset();
    ball_set_kicker(arg0, 2, 0);
    if (player_attack_dir(arg0) == 0) {
        mode = 0xFE400000;
    }
    h = angle_from_point(D_800F9428, mode, NULL);
    p = D_800F9428 - 0x1700;
    *(s16 *)(p + 0x1704) = h;
    if (*(s32 *)(p + 0x1720) < 0x1000) {
        *(s32 *)(p + 0x1720) = 0x1000;
    }
    d = obj_dist2_to_point(D_800F9428, mode, NULL);
    r = dist2_between_objects(D_800F9428, arg0 < 11 ? 11 : 0);
    sp = 0x96000;
    switch (arg1) {
    case 0:
        if (d <= 0x1C70E38) {
            k = 0x88888;
            a = r;
            if ((r <= 0xA3C28 && d > 0x1C6E39) || r <= 0x28D70) {
                a = d;
            }
            if (a > 0xFFE001) {
                a = 0xFFE001;
            }
        } else {
            a = d;
            if (d <= 0x2C6F8E3) {
                k = 0x13A06C;
            } else {
                k = 0x162FC9;
            }
        }
        t = fixed_div(SquareRoot0_v3(a) << 12, 0x96000);
        D_800F7D28[23].vz = fixed_div(k, t);
        break;
    case 1:
        *(s32 *)(p + 0x1724) = 0;
        t = fixed_div(d, 0x96000);
        break;
    case 2:
        sp = 0x60000;
        if (r < d >> 1) {
            r = d;
        }
        if (r > 0x7FFFFD) {
            r = 0x7FFFFD;
        }
        t = fixed_div(SquareRoot0_v3(r) << 12, 0x60000);
        *(s32 *)(p + 0x1724) = fixed_div(0xDA74 - *(s32 *)(p + 0x1720), t);
        break;
    }
    D_800F7D28[23].speed = sp;
    D_800F7D28[23].gravity = 0;
    D_800F7D28[23].unk8C = mode;
    D_800F7D28[23].unk90 = 0;
    D_800F7D28[23].unk94 = 0;
    D_800F7D28[23].unk6C = t >> 12;
    ball_path_refresh();
    task_start((int)&D_80079C8C, 0x27);
}
