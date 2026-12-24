/* player_shoot_task - Plays a shot at goal: the player swings his leg back while the shoot button is held to fill the power gauge, then strikes, with a different move for long, powerful or behind-him shots. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;
    s16 spin;
    s16 unk08;
    s16 unk0A;
    u8  pad0C[0x18 - 0x0C];
    s32 x;
    s32 y;
    s32 z;
    s32 vz;
    s32 gravity;
    s32 unk2C;
    s32 speed;
    s32 accel;
    u8  pad38[0x7E - 0x38];
    s16 unk7E;
    u8  pad80[0xBF - 0x80];
    u8  unkBF;
    u8  shot_power;
    u8  padC1[0x100 - 0xC1];
} Obj;
typedef struct {
    s32 a0;
    s16 a4;
    u8 a6;
    u8 a7;
    u16 a8;
    u16 aA;
} Kick;
extern Obj D_800F7D28[24];
extern Kick D_800D2A88[];
extern u16 D_800F7D0C[];
extern u16 D_800F77BC[];
extern s16 D_800F9560[];
u8 anim_length(u16);
void player_task_restart(u8);
s32 dist2_to_attacked_goal(void *, u8);
void player_shoot_basic(s32, u8, s16, u16);
u16 angle_diff(s16, s16);
void anim_wait_end(void *);
s16 shot_direction_get(s32, u8, s32);
int shot_power_gauge_get();
int player_reach_ball_for_kick();
int shot_anim_class();
void player_anim_start_turned();
void player_anim_start_add_turn();
void kick_line_up_with_ball();
void task_sleep();

void player_shoot_task(Obj *o, u8 idx) {
    s32 flag;
    u8 wait;
    s16 ang;
    u32 k;
    u8 b;
    u8 n;
    u16 anim;
    s16 off;
    s32 v;
    s32 v2;
    u16 dir;
    u16 m;
    u16 i;
    s16 s;
    Kick *e;

    wait = o->unkBF;
    if (player_reach_ball_for_kick(o, idx, 0x19A1) == -1) {
        player_task_restart(idx);
        return;
    }
    ang = shot_direction_get((s32)o, idx, 0);
    k = shot_anim_class(o, idx, ang);
    flag = k & 0x80;
    k &= 0xF;
    o->spin = ang;
    D_800F7D28[23].accel = o->accel = -(o->speed / 12);
    D_800F7D28[23].speed = o->speed;
    D_800F7D28[23].heading = o->heading;
    if (k < 4) {
        b = shot_power_gauge_get(idx) & 0xFE;
        if (flag) {
            b |= 1;
        }
        player_anim_start_turned(o, idx, 0xC, 0x100, 0x71, b);
        if (o->flags & 4) {
            if (wait == 0) {
                m = o->flags & 3;
                for (i = 0; i < 16; i++) {
                    if (!(D_800F7D0C[m] & D_800F77BC[m])) {
                        break;
                    }
                    if (shot_power_gauge_get(idx) >= 16) {
                        break;
                    }
                    task_sleep(1);
                }
            } else {
                task_sleep(1);
            }
        } else {
            task_sleep(o->shot_power);
        }
        if ((u32)dist2_to_attacked_goal(o, idx) > 0x3FF001) {
            k = (u8)(k + 2);
        }
        if ((u16)shot_power_gauge_get(idx) >= 8) {
            k = (u8)(k + 1);
        }
    }
    e = &D_800D2A88[k];
    b = e->a7;
    n = e->a6;
    anim = e->a8;
    off = e->a4;
    v = e->a0;
    n = n - b;
    if (n == 0) {
        n = 1;
    }
    b = b * 2;
    if (flag) {
        anim ^= 1;
        off = -off;
        v2 = ang + e->aA;
        dir = v2 & 0xFFF;
    } else {
        dir = (ang - e->aA) & 0xFFF;
    }
    if (k < 4) {
        player_anim_start_turned(o, idx, anim, 0x100, 0x71, b);
        o->unk7E = (s16)angle_diff(dir, o->unk0A) / n;
        kick_line_up_with_ball(o, idx, n, ang, (s16)(dir + off), v, 0);
        o->spin = dir;
        o->vz = 0;
        o->gravity = 0x1000;
        task_sleep(n);
        o->accel = -o->speed / (u8)((anim_length(anim) >> 2) + 1);
        player_shoot_basic((s32)o, idx, ang, 0);
        anim_wait_end(o);
        s = D_800F9560[idx];
        player_anim_start_add_turn(o, idx, 0, 0x100, 0xE3, 0);
        o->spin = s;
    } else {
        player_anim_start_turned(o, idx, anim, 0x100, 0, b);
        kick_line_up_with_ball(o, idx, n, ang, (s16)(dir + off), v, 1);
        task_sleep(5);
        o->unk7E = 0xB6;
        o->spin = dir;
        o->vz = 0;
        o->gravity = 0x1000;
        task_sleep(10);
        player_shoot_basic((s32)o, idx, ang, 0);
        o->accel = -(o->speed / 14);
        task_sleep(14);
        o->accel = 0;
        o->speed = 0;
        task_sleep(0x16);
        o->speed = 0x59F3;
        task_sleep(0x11);
        o->speed = 0;
        anim_wait_end(o);
        player_anim_start_add_turn(o, idx, 0, 0x100, 0xE3, 0);
    }
    task_sleep(2);
    player_task_restart(idx);
}
