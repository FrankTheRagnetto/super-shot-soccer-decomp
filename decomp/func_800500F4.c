/* ball_trap_move_run - Carries out the trapping move chosen for a player: he moves so that the right part of his body meets the ball, plays the animation and, if the ball really arrives there, controls it, otherwise he just slows down and carries on. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s32 x, y, z, pad; } Vec3;

typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 f6; s16 f8; s16 fA; u8 padC[0x18 - 0xC];
    s32 x; s32 y; s32 z; s32 f24; s32 f28; s32 f2C; s32 f30; s32 f34;
    u8 pad38[0x44 - 0x38]; s32 f44; s32 f48; s32 f4C; u8 pad50[0x64 - 0x50];
    s32 f64; u8 pad68[0x6E - 0x68];
    u16 f6E; u8 pad70[0x82 - 0x70]; s16 f82; u8 pad84[0x8C - 0x84];
    s32 f8C; s32 f90; s32 f94; u8 pad98[0xC0 - 0x98];
    u8 fC0; u8 fC1; u8 fC2; u8 padC3[0x100 - 0xC3];
} Obj;

typedef struct {
    u8 b0; u8 b1; u8 b2; u8 b3;
    s32 f4;
    s32 f8;
    s16 fC;
    u16 anim;
    s16 f10;
    u16 pad12;
} Shot;

extern Obj D_800F7D28[24];
extern u8 D_800F7C71;
extern u8 D_800F0F42;
extern u16 D_800F9560[];
extern Shot D_800D172C[];
extern Shot D_800D18BC[];
extern Shot D_800D1A4C[];

s16 angle_from_anchor(Obj *);
s16 angle_sub_signed(s16, s16);
u16 angle_diff(s16, s16);
s32 rsin(s32);
s32 rcos_v3(s32);
s32 fixed_mul(s32, s32);
s32 player_in_run_anim(Obj *);
void player_anim_start_turned(Obj *, u8, s32, s32, s32, s32);
void player_anim_start_add_turn(Obj *, u8, s32, s32, s32, s32);
void move_to_point_in_frames(Obj *, Vec3 *, u8);
void obj_jump_to_point_in_frames(Obj *, Vec3 *, u8);
u8 run_anim_matching_start_frame(Obj *, s8);
s32 ball_wait_while_touching(Obj *, s32, u8, u16);
void ball_trap_touch_and_follow(Obj *, u8, u8, u8, s32, s16, s16);
void obj_brake_and_wait(Obj *, s32, u8, u8);
void ball_push_down_if_owner(u8, s32, s32);
void player_gain_ball(Obj *, u8, u8);
void ball_stop_if_owner(u8);
void dribble_push_ball_ahead(Obj *, u8, s16, u16, s32, s32);
void task_sleep(s32);

void ball_trap_move_run(Obj *arg0, u8 arg1)
{
    Vec3 d;
    Vec3 pos;
    Shot *e;
    u8 cur;
    u16 anim;
    u8 idx;
    u8 mode;
    u8 n;
    s16 ang;
    s16 base;
    s16 off;
    s16 heading;
    s16 step;
    s32 a;
    s32 len;
    s32 r;
    s32 dx, dy, dz, dist;
    s16 t;
    s32 from;
    s32 ex;
    u16 spd;

    n = arg0->fC1;
    idx = arg0->fC0;
    mode = arg0->fC2;
    ang = angle_from_anchor(arg0);
    base = arg0->f82;
    cur = D_800F7C71;
    switch (mode) {
    case 0:
        e = &D_800D172C[idx];
        anim = e->anim;
        off = e->fC;
        heading = (D_800F9560[arg1] - e->f10) & 0xFFF;
        if (angle_sub_signed(arg0->fA, ang) > 0) {
            anim ^= 1;
            off = -off;
            heading = (D_800F9560[arg1] + e->f10) & 0xFFF;
        }
        break;
    case 1:
        e = &D_800D18BC[idx];
        anim = e->anim;
        off = e->fC;
        heading = (base - e->f10) & 0xFFF;
        if (angle_sub_signed(arg0->fA, base) > 0) {
            anim ^= 1;
            off = -off;
            heading = (base + e->f10) & 0xFFF;
        }
        break;
    case 2:
        e = &D_800D1A4C[idx];
        anim = e->anim;
        off = e->fC;
        heading = arg0->fA - e->f10;
        break;
    }
    from = arg0->fA;
    len = e->f8;
    arg0->f6 = heading;
    t = angle_diff(heading, from);
    step = t / n;
    a = heading + off;
    d.x = fixed_mul(rsin(a), len);
    d.y = fixed_mul(rcos_v3(a), len);
    d.z = fixed_mul(e->f4, arg0->f64);
    pos.x = arg0->f8C + d.x;
    pos.y = arg0->f90 + d.y;
    pos.z = arg0->f94 - d.z;
    if (pos.z < 0) {
        pos.z = 0;
    }
    if (anim == 0xCC || anim == 0x34) {
        if (player_in_run_anim(arg0) == -1) {
            player_anim_start_turned(arg0, arg1, 0x34, 0x180, step, 0);
        }
        move_to_point_in_frames(arg0, &pos, n);
    } else {
        if (anim == 0xCE) {
            ex = run_anim_matching_start_frame(arg0, 0);
            spd = 0x100;
        } else {
            ex = 0;
            spd = (e->b0 << 8) / n;
        }
        player_anim_start_turned(arg0, arg1, anim, spd, step, ex);
        arg0->f30 = fixed_mul(arg0->f30, 0xC00);
        arg0->f34 = -(arg0->f30 / 15);
        if (e->b2 != 0) {
            if (ball_wait_while_touching(arg0, arg1, cur, e->b2) == 0) {
                n -= e->b2;
                if (n < 2) {
                    n = 2;
                }
                obj_jump_to_point_in_frames(arg0, &pos, n);
            }
        } else {
            move_to_point_in_frames(arg0, &pos, n);
        }
    }
    if (anim == 0xCC) {
        r = ball_wait_while_touching(arg0, arg1, cur, n - 2);
        if (r == 0) {
            player_anim_start_turned(arg0, arg1, 0xCC, 0x100, step, 0);
            r = ball_wait_while_touching(arg0, arg1, cur, 2);
        }
    } else {
        r = ball_wait_while_touching(arg0, arg1, cur, n);
    }
    dx = (D_800F7D28[23].x + d.x - arg0->x) >> 12;
    dy = (D_800F7D28[23].y + d.y - arg0->y) >> 12;
    dx = dx * dx;
    dy = dy * dy;
    dz = D_800F7D28[23].z - d.z - arg0->z;
    dist = dx + dy;
    if (r == 0 && dist <= 0x19A0 && dz <= 0x51EB7 && cur == D_800F7C71 && D_800F0F42 == 0x17) {
        switch (anim & 0xFFFE) {
        case 0x34:
            if (arg1 != 0 && arg1 != 0xB) {
                player_gain_ball(arg0, 5, arg1);
            }
            dribble_push_ball_ahead(arg0, arg1, arg0->fA, 4, 0x1CCC, 0x1B4E8);
            ball_push_down_if_owner(arg1, 0, 0x555553);
            break;
        case 0xC0:
        case 0xC2:
            if (arg1 != 0 && arg1 != 0xB) {
                player_gain_ball(arg0, 5, arg1);
            }
            ball_stop_if_owner(arg1);
            t = arg0->fA;
            if (arg0->f6E & 1) {
                t -= 0x400;
            } else {
                t += 0x400;
            }
            arg0->heading = t;
            if ((anim & 0xFFFE) == 0xC2) {
                arg0->f30 = 0xBF25;
                arg0->f34 = -0x17E4;
                task_sleep(8);
            } else {
                arg0->f30 = 0xA77B;
                arg0->f34 = -0x37D3;
                task_sleep(3);
            }
            break;
        case 0xB2:
            ball_trap_touch_and_follow(arg0, arg1, 8, 1, 0x369D0, base, 0xE3);
            break;
        case 0xB4:
            ball_trap_touch_and_follow(arg0, arg1, 0xC, 1, 0x1B4E8, base, 0xE3);
            break;
        case 0xB6:
            ball_trap_touch_and_follow(arg0, arg1, 0xF, 1, 0x369D0, base, 0xE3);
            break;
        case 0xB8:
            ball_trap_touch_and_follow(arg0, arg1, 6, 1, 0x369D0, base, 0xE3);
            break;
        case 0xBA:
            ball_trap_touch_and_follow(arg0, arg1, 8, 1, 0x369D0, base, 0xE3);
            break;
        case 0xBC:
            ball_trap_touch_and_follow(arg0, arg1, 4, 1, 0x369D0, base, 0xE3);
            break;
        case 0xBE:
            ball_trap_touch_and_follow(arg0, arg1, 8, 1, 0x369D0, base, 0xE3);
            break;
        case 0xCC:
            ball_trap_touch_and_follow(arg0, arg1, 2, 0, 0x88888, base, 0xE3);
            break;
        case 0xCE:
            ball_trap_touch_and_follow(arg0, arg1, 8, 0, 0x88888, base, 0xE3);
            break;
        case 0xD0:
            ball_trap_touch_and_follow(arg0, arg1, 4, 0, 0x369D0, base, 0xE3);
            break;
        case 0xD4:
            ball_trap_touch_and_follow(arg0, arg1, 6, 0, 0x369D0, base, 0xE3);
            break;
        case 0xC4:
            ball_trap_touch_and_follow(arg0, arg1, 0xA, 1, 0x6D3A0, base, 0x400);
            break;
        case 0xC6:
        case 0xC8:
            ball_trap_touch_and_follow(arg0, arg1, 7, 1, 0x6D3A0, base, 0x400);
            break;
        case 0xCA:
            if (arg1 != 0 && arg1 != 0xB) {
                player_gain_ball(arg0, 5, arg1);
            }
            dribble_push_ball_ahead(arg0, arg1, base, 7, 0x1CCC, 0x1B4E8);
            ball_push_down_if_owner(arg1, 0, 0x555553);
            task_sleep(7);
            player_anim_start_add_turn(arg0, arg1, 0x30, 0x100, 0xE3, 0);
            arg0->f6 = base;
            arg0->f30 = arg0->f44;
            arg0->f2C = arg0->f4C;
            arg0->f34 = arg0->f48;
            task_sleep(1);
            arg0->fA = base;
            break;
        }
    } else {
        switch (anim & 0xFFFE) {
        case 0xC0:
        case 0xC2:
            t = arg0->fA;
            if (arg0->f6E & 1) {
                t -= 0x400;
            } else {
                t += 0x400;
            }
            arg0->heading = t;
            if ((anim & 0xFFFE) == 0xC2) {
                arg0->f30 = 0xBF25;
                arg0->f34 = -0x17E4;
                task_sleep(8);
            } else {
                arg0->f30 = 0xA77B;
                arg0->f34 = -0x37D3;
                task_sleep(3);
            }
            break;
        case 0x34:
            obj_brake_and_wait(arg0, arg1, 4, 0);
            break;
        case 0xB2:
            obj_brake_and_wait(arg0, arg1, 8, 1);
            break;
        case 0xB4:
            obj_brake_and_wait(arg0, arg1, 0xC, 1);
            break;
        case 0xB6:
            obj_brake_and_wait(arg0, arg1, 0xF, 1);
            break;
        case 0xB8:
            obj_brake_and_wait(arg0, arg1, 6, 1);
            break;
        case 0xBA:
            obj_brake_and_wait(arg0, arg1, 8, 1);
            break;
        case 0xBC:
            obj_brake_and_wait(arg0, arg1, 4, 1);
            break;
        case 0xBE:
            obj_brake_and_wait(arg0, arg1, 8, 1);
            break;
        case 0xCC:
            obj_brake_and_wait(arg0, arg1, 2, 0);
            break;
        case 0xCE:
            obj_brake_and_wait(arg0, arg1, 8, 0);
            break;
        case 0xD0:
            obj_brake_and_wait(arg0, arg1, 4, 0);
            break;
        case 0xD4:
            obj_brake_and_wait(arg0, arg1, 6, 0);
            break;
        case 0xC4:
            obj_brake_and_wait(arg0, arg1, 0xA, 1);
            break;
        case 0xC6:
        case 0xC8:
            obj_brake_and_wait(arg0, arg1, 7, 1);
            break;
        case 0xCA:
            obj_brake_and_wait(arg0, arg1, 7, 1);
            break;
        }
    }
}
