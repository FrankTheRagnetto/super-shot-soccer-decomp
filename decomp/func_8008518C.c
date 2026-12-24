/* keeper_first_time_clear - Sends the goalkeeper to meet a loose ball and play it away first time with foot, chest or head, trying the centre of the pitch and then either side. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u16 D_800FB596;
extern u8 D_800F0F42;
extern s32 D_800E9658;
typedef struct { u8 a; u8 b; u16 c; } Res;
int first_time_pass_move_find(void *, u8, u8, Res *, int);
int first_time_kick_move_find(void *, u8, Res *, s16);
int first_time_shot_move_find(void *, u8, Res *);
void first_time_pass_move_run(void *, u8);
void first_time_kick_move_run(void *, u8);
void first_time_shot_move_run(void *, u8);
u32 obj_dist2_to_target(void *);
s16 angle_from_point(void *, s32, s32);
u8 pass_target_find(void *, u8, s16);
u8 rand_byte(void);
s32 keeper_run_speed_get(u8);
s32 keeper_ball_meet_point_set(void *, u8, u8, s32);
s32 keeper_restart_role(u8);
void task_sleep();
int fixed_mul();
int keeper_run_to_spot_facing_ball();
int ball_rebound_off_player();

typedef struct {
    u8 pad0[0x64];
    s32 w64;    /* 0x64 */
    u8 pad68[0x18];
    u16 h80;    /* 0x80 */
    u8 pad82[0x3C];
    u8 bBE;     /* 0xBE */
    u8 padBF;
    u8 bC0;     /* 0xC0 */
    u8 bC1;     /* 0xC1 */
    u8 bC2;     /* 0xC2 */
    u8 padC3[9];
    s32 wCC;    /* 0xCC */
} Obj;

void keeper_first_time_clear(Obj *p, u8 id)
{
    s16 ang[3];
    Res res;
    u8 flag;
    s32 x;
    s32 s6;
    s32 s7;
    u8 save;
    u16 i;
    s16 a;
    u8 t;

    fixed_mul(0x199999, p->w64);
    s6 = keeper_ball_meet_point_set(p, id, 2, 0x3C);
    x = keeper_run_speed_get(id);
    save = D_800FB596;
    flag = 0;
    if (obj_dist2_to_target(p) > 0x1210) {
        s7 = -1;
    }
    do {
        task_sleep(1);
        if (s6 == -1) {
            s6 = keeper_ball_meet_point_set(p, id, 2, 0x3C);
            if (s6 == 0) {
                flag = 0;
                s7 = -1;
            } else if (s7 == 0) {
                flag = 0;
                s7 = -1;
            }
        }
        if (s7 == -1) {
            s7 = keeper_run_to_spot_facing_ball(p, id, 0x1B4, &flag, x);
        }
        a = angle_from_point(p, 0, 0);
        ang[0] = a;
        if (D_800E9658 & 1) {
            ang[1] = a - 0x2AA;
            ang[2] = a + 0x2AA;
        } else {
            ang[1] = a + 0x2AA;
            ang[2] = a - 0x2AA;
        }
        for (i = 0; i < 3; i++) {
            if (first_time_kick_move_find(p, id, &res, ang[i]) == 0) {
                p->bC0 = res.a;
                p->bC1 = res.b;
                p->h80 = res.c;
                first_time_kick_move_run(p, id);
                return;
            }
            if (i == 0) {
                if (first_time_shot_move_find(p, id, &res) == 0) {
                    p->bC0 = res.a;
                    p->bC1 = res.b;
                    p->h80 = res.c;
                    first_time_shot_move_run(p, id);
                    return;
                }
            }
            t = pass_target_find(p, id, ang[i]);
            if (first_time_pass_move_find(p, id, t, &res, 0xB33) == 0) {
                p->bC2 = t;
                p->wCC = 0;
                p->bC0 = res.a;
                p->bC1 = res.b;
                p->h80 = res.c;
                first_time_pass_move_run(p, id);
                return;
            }
        }
        if (p->bBE != 0) {
            ball_rebound_off_player(p, id, (u16)((rand_byte() + 0x100) * 4), 0, 0);
        }
    } while (keeper_restart_role(id) == 0 && D_800F0F42 >= 0x17 && save == D_800FB596);
}
