/* keeper_go_and_save - Sends the goalkeeper to the spot where he can meet the ball and, as soon as a save move fits, makes him do it; a special shot too strong to stop throws him backwards. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s32 vx, vy, vz, pad; } VECTOR;

typedef struct Obj {
    u16 flags;      /* 0x00 */
    u8 unk2;        /* 0x02 */
    u8 unk3;        /* 0x03 */
    u16 heading;    /* 0x04 */
    s16 unk6;       /* 0x06 */
    u8 pad8[0x18 - 0x8];
    s32 x;          /* 0x18 */
    s32 y;          /* 0x1C */
    s32 z;          /* 0x20 */
    u8 pad24[0x30 - 0x24];
    s32 unk30;      /* 0x30 */
    s32 unk34;      /* 0x34 */
    u8 pad38[0x100 - 0x38];
} Obj;

typedef struct TrailPoint { s32 x; s32 y; s32 z; s32 w; } TrailPoint;

extern TrailPoint D_800F7918[];
extern u16 D_800FB596;
extern u8 D_800F0F42;
extern Obj D_800F7D28[];
extern u16 D_800F9560[];
extern u32 D_800E9780[];

void obj_anim_change();
u8 player_attack_dir();
int special_shot_catchable_phase();
u32 obj_dist2_to_target();
int keeper_run_speed_get();
int keeper_dive_reach_get();
int player_jump_reach_get();
int keeper_ball_meet_point_set();
void keeper_knocked_back();
int keeper_run_to_spot_facing_ball();
int keeper_save_move_pick();
void keeper_save_run();
void task_sleep();
void special_shot_on_touch();

void keeper_go_and_save(Obj *arg0, u8 arg1, u8 arg2, u8 arg3) {
    VECTOR v;
    u8 b30;
    u8 b31;
    s32 i34;
    u8 old;
    s32 r3C;
    s32 r40;
    s32 r44;
    s32 res;
    s32 res2;
    u8 c;
    s32 t;
    s32 h;
    u16 i;
    u32 *dist;
    u32 *tab;
    s32 neg;
    Obj *objs;
    Obj *base;

    r40 = player_jump_reach_get(arg1);
    r44 = keeper_dive_reach_get(arg1);
    res = keeper_ball_meet_point_set(arg0, arg1, arg2, arg3);
    r3C = keeper_run_speed_get(arg1);
    b30 = 0;
    old = D_800FB596;
    if (obj_dist2_to_target(arg0) > 0x1210) {
        res2 = -1;
    }
    while (1) {
        if (res == -1) {
            res = keeper_ball_meet_point_set(arg0, arg1, arg2, arg3);
            if (res == 0 || res2 == 0) {
                b30 = 0;
                res2 = -1;
            }
        }
        if (res2 == -1) {
            res2 = keeper_run_to_spot_facing_ball(arg0, arg1, 0x1B4, &b30, r3C);
            if (res2 == 0 && (u8)(arg2 - 4) < 2) {
                arg2 = 6;
            }
        }
        c = keeper_save_move_pick(arg0, arg1, &b31, &i34, r40, r44);
        if (c < 0x63) {
            break;
        }
        h = D_800FB596;
        if (old != h) {
            return;
        }
        if (D_800F0F42 != 0x17) {
            return;
        }
        if (arg0->unk2 != arg0->unk3) {
            return;
        }
        base = D_800F7D28;
        h = base[23].heading;
        t = h & 0xFFF;
        if (player_attack_dir(arg1) == 0) {
            if (t < 0x800 && base[23].x <= 0x12147A8) {
                return;
            }
        } else {
            if (t >= 0x801 && base[23].x > -0x12147A9) {
                return;
            }
        }
        task_sleep(1);
    }
    if (special_shot_catchable_phase(arg1) == -1) {
        v.vx = D_800F7918[i34].x;
        v.vy = D_800F7918[i34].y;
        v.vz = D_800F7918[i34].z;
        keeper_save_run(arg0, arg1, c, b31, i34, &v, 1);
        return;
    }
    arg0->unk6 = D_800F9560[arg1];
    arg0->unk34 = 0;
    arg0->unk30 = 0;
    obj_anim_change(arg0, arg1, 0xE, 0x100, 0xE3, 0);
    i = 0;
    tab = D_800E9780;
    dist = tab + arg1;
    neg = -1;
    objs = D_800F7D28;
    goto test;
wait:
    task_sleep(1);
    i++;
test:
    if (i >= 0x78) {
        return;
    }
    if (special_shot_catchable_phase(arg1) == neg) {
        return;
    }
    if (*dist >= 0x2E69 || objs[23].z > 0xDA73F) {
        goto wait;
    }
    special_shot_on_touch(arg1);
    keeper_knocked_back(arg0, arg1);
}
