/* keeper_with_ball_behaviour - The goalkeeper's behaviour while holding the ball: he walks out from his goal, bounces the ball or waits, then passes, kicks it long or fires a keeper special shot as chosen. */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;     /* 0x04 */
    s16 spin;        /* 0x06 */
    s16 unk08;
    s16 unk0A;       /* 0x0A */
    u8  pad0C[0x18 - 0x0C];
    s32 x;           /* 0x18 */
    s32 y;
    s32 z;           /* 0x20 */
    s32 unk24;
    s32 unk28;
    s32 unk2C;       /* 0x2C */
    s32 speed;       /* 0x30 */
    s32 accel;       /* 0x34 */
    u8  pad38[0x6B - 0x38];
    u8  unk6B;
    u8  pad6C[0x73 - 0x6C];
    u8  unk73;
    s16 unk74;
    u8  pad76[0xC0 - 0x76];
    u8  unkC0;
    u8  padC1[0x100 - 0xC1];
} Obj;

extern Obj D_800F7D28[];
extern u8 D_80082258[];
extern u8 D_80102BA8;
extern u8 D_80102BA9;
extern u8 D_800F0EE5;
extern u8 D_800F0F42;
extern u16 D_800E9658;
extern u32 D_800EC598[][22];

void task_start_arg1();
void task_sleep(s32);
void ball_scale_set(s32);
void player_anim_start_turned();
u8 player_attack_dir(s16);
void match_event_push(u8, u8, u8);
s32 player_action_changed(Obj *);
void ball_hand_holder_set(u8, u8);
void ball_hand_holder_clear_if(u8);
void special_onball_start(Obj *, u8, u8);
s16 angle_from_point(Obj *, s32, s32);
void player_stop_stand(Obj *, u8);
void player_pass_at_restart(Obj *, u8, u8, s32, s32);
void player_kick_ball(Obj *, u8, s16, u16);
void player_kick_charged(Obj *, u8, s16, u16);
void player_shoot(Obj *, u8, s16, u16);
void anim_wait_end(Obj *);
void anim_wait_frame(Obj *, u8);
u8 rand_byte(void);
u8 rand_below(u8);
s32 fixed_mul(s32, s32);
void ball_launch_start(s16, s32, s32, s32, s32, s32);
void pass_heading_or_cross(Obj *, u8);
s16 ball_dir_to_lead_point_b(u8, s32);
u8 keeper_wait_anim_or_kick_choice(Obj *, u8, u16);
void crowd_react_hush(void);

void keeper_with_ball_behaviour(Obj *obj, u8 id) {
    u8 r;
    u8 flag;
    u16 t;
    s16 ang;
    s32 d;
    u16 n;
    s16 i;
    u8 k;

    D_80102BA8 = 0;
    obj->unkC0 = 0;
    task_start_arg1(D_80082258, 9, id);
    r = 0;
    flag = 0;
    if (D_800F7D28[23].x > 0) {
        ang = 0x400;
        flag = obj->x > 0x1844446;
    } else {
        ang = -0x400;
        if (obj->x < (s32)0xFE7BBBBA) {
            flag = 1;
        }
    }
    ball_hand_holder_set(id, 0);
    D_800F0F42 = D_800F0EE5 = id;
    obj->heading = ang;
    obj->spin = ang;
    obj->unk0A = ang;
    if (flag == 1) {
        obj->unk2C = 0x6000;
        obj->speed = 0;
        obj->accel = 0x800;
        player_anim_start_turned(obj, id, 0x1A, 0x14C, 0xE3, 0);
        r = keeper_wait_anim_or_kick_choice(obj, id, 0x39);
        if (r == 0) {
            obj->accel = -(obj->speed / 5);
            r = keeper_wait_anim_or_kick_choice(obj, id, 5);
        }
    }
    t = D_800E9658;
    D_800F0EE5 = id;
    D_800F0F42 = id;
    obj->speed = 0;
    while (r == 0) {
        if (rand_byte() < 0xCC) {
            D_800F0EE5 = id;
            D_800F0F42 = id;
            player_anim_start_turned(obj, id, 0x16A, 0x100, 0xE3, 0);
            r = keeper_wait_anim_or_kick_choice(obj, id, 0x10);
            if (r != 0) {
                break;
            }
            ball_hand_holder_clear_if(id);
            D_800F7D28[23].unk28 = 0x1333;
            D_800F7D28[23].unk24 = 0xFFFDF000;
            task_sleep(0xE);
            ball_hand_holder_set(id, 0);
            D_800F0EE5 = id;
            D_800F0F42 = id;
            r = keeper_wait_anim_or_kick_choice(obj, id, 0);
            if (r != 0) {
                break;
            }
        }
        if (rand_byte() < 0xCC) {
            player_anim_start_turned(obj, id, 0x16F, 0x100, 0xE3, 0);
            r = keeper_wait_anim_or_kick_choice(obj, id, 0);
            if (r != 0) {
                break;
            }
        }
        if ((u16)(D_800E9658 - t) > 0x12C) {
            r = 3;
        }
        task_sleep(1);
    }
    if (!(obj->flags & 4)) {
        obj->unkC0 = rand_below(10) + 10;
    }
    flag = obj->unk6B;
    switch (r) {
    case 1:
        k = D_80102BA9;
        obj->spin = ball_dir_to_lead_point_b(k, fixed_mul(D_800F7D28[k].speed, 0x800));
        if (D_800EC598[id][k] <= 0x2C6F8E3) {
            player_anim_start_turned(obj, id, 0x164, 0x100, 0xE3, 0);
            anim_wait_frame(obj, 0x16);
        } else {
            player_anim_start_turned(obj, id, 0x162, 0x100, 0xE3, 0);
            anim_wait_frame(obj, 0x1E);
        }
        ball_hand_holder_clear_if(id);
        player_pass_at_restart(obj, id, k, 3, 0);
        break;
    case 2:
        player_anim_start_turned(obj, id, 0x162, 0x100, 0xE3, 0);
        anim_wait_frame(obj, 0x1E);
        ball_hand_holder_clear_if(id);
        D_800F0F42 = id;
        player_kick_ball(obj, id, obj->spin & 0xFFF, 2);
        break;
    case 3:
    case 4:
        if (flag == 0) {
            ball_hand_holder_set(id, 2);
        } else {
            ball_hand_holder_set(id, 0);
        }
        pass_heading_or_cross(obj, id);
        ang = angle_from_point(obj, 0, 0) & 0xFFF;
        obj->spin = ang;
        obj->unk2C = 0xC000;
        obj->speed = 0;
        obj->accel = 0;
        if (player_attack_dir(id) == 0) {
            d = obj->x - 0x12147A9;
        } else {
            d = -0x12147A9 - obj->x;
        }
        if (d <= 0xA3D6F) {
            obj->unk2C = d / 30;
        }
        player_anim_start_turned(obj, id, 0x168, 0x100, 0x38, flag);
        anim_wait_frame(obj, 0x12);
        obj->accel = 0x1000;
        anim_wait_frame(obj, 0x20);
        ball_hand_holder_clear_if(id);
        D_800F7D28[23].z += (s32)0xFFFF258C;
        ball_launch_start(obj->spin, obj->speed, 0, -0x14CC, 0x1333, 1);
        task_sleep(0xF);
        obj->accel = -obj->speed / 15;
        D_800F0F42 = id;
        player_kick_charged(obj, id, ang, 2);
        match_event_push(9, id, 0);
        break;
    case 0xD7:
    case 0xD8:
    case 0xD9:
        crowd_react_hush();
        special_onball_start(obj, id, r + 0x80);
        ball_hand_holder_set(id, 0);
        obj->accel = 0;
        obj->speed = 0;
        player_anim_start_turned(obj, id, 0x58, 0x66, 0x38, 0);
        anim_wait_frame(obj, 0xC);
        ball_hand_holder_clear_if(id);
        D_800F7D28[23].unk24 = 0;
        D_800F7D28[23].unk28 = 0;
        D_800F7D28[23].accel = 0;
        D_800F7D28[23].speed = 0;
        i = obj->spin;
        D_800F7D28[23].unk0A = i;
        i = 0;
        while (obj->unk73 < 0x26) {
            D_800F7D28[23].unk08 -= i;
            i += 10;
            task_sleep(1);
        }
        anim_wait_frame(obj, 0x26);
        obj->unk74 = 0x100;
        while (obj->unk73 < 0x2D) {
            D_800F7D28[23].unk08 -= i;
            i += 10;
            task_sleep(1);
        }
        D_800F0F42 = id;
        player_shoot(obj, id, 0, 0x1D);
        d = 0x1000;
        for (n = 0; n < 4; n++) {
            ball_scale_set(d);
            d += 0x2AAA;
            task_sleep(1);
        }
        task_sleep(1);
        ball_scale_set(0x1000);
        break;
    }
    anim_wait_end(obj);
    player_stop_stand(obj, id);
    while (player_action_changed(obj) != 1) {
        task_sleep(1);
    }
}
