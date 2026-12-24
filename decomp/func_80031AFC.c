/* dribble_jog_touch - While the player in control runs with the ball at normal speed, he taps it ahead with small touches, and uses his body to slow or push aside an opponent who gets too close. (name and description are a best reading, not yet confirmed) */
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
    s32 pos[3];
    s32 vz;
    s32 gravity;
    s32 unk2C;
    s32 speed;
    s32 accel;
    u8  pad38[0x48 - 0x38];
    s32 unk48;
    s32 unk4C;
    u8  pad50[0x6E - 0x50];
    u16 unk6E;
    u8  pad70[0x73 - 0x70];
    u8  unk73;
    u16 unk74;
    u8  pad76[0x80 - 0x76];
    s16 unk80;
    u8  pad82[0x100 - 0x82];
} Obj;

extern Obj D_800F7D28[24];
extern s16 D_800F9560[];
extern u32 D_800E9780[];
extern u16 D_800D1494[];

void obj_anim_change(void *, u8, u16, u16, s16, u8);
void dribble_push_ball_ahead(void *, u8, s16, u16, s32, s32);
s32 opponent_nearest_ball();
s32 obj_dist_to_point();
void point_at_angle_from_obj();
s32 angle_between_objects();
s32 angle_diff();
s32 angle_sub_signed();
int run_anim_start_frame();
int dribble_catch_up_ball();
void player_anim_start_turned();
void dribble_follow_through();
int opponent_can_be_held_off();

void dribble_jog_touch(Obj *p, u8 id, u16 pw) {
    s16 h;
    s16 a;
    s32 t;
    u16 n;
    u16 anim;
    s16 d;
    s32 r;

    h = p->unk80;
    a = p->unk0A;
    t = opponent_nearest_ball(p, id);
    if (t == 0x1F) {
        if (dribble_catch_up_ball(p, id, 0x24, 0x180, 0xB64) == -1) {
            return;
        }
        p->accel = p->unk48;
        p->unk2C = p->unk4C;
        p->heading = p->spin = h;
        if ((p->unk6E & 0xFFFE) == 0x24) {
            p->unk74 = D_800D1494[p->unk73];
        } else {
            player_anim_start_turned(p, id, 0x24, 0x180, 0xE3, 0);
        }
        if (pw >= 3) {
            n = 14;
        } else {
            n = 7;
        }
        dribble_push_ball_ahead(p, id, h, n, 0x1CCC, 0x28F5C);
        if (n > 0x10) {
            n = 0x10;
        }
        dribble_follow_through(p, id, 1, h, a, n, 1);
        return;
    }
    anim = 0x24;
    d = angle_diff(p->unk0A, D_800F9560[t]);
    if (d < 0x300) {
        if (opponent_can_be_held_off(t, 0) == 1) {
            if ((u32)angle_diff(p->unk0A, D_800F7D28[t].heading) < 0x400) {
                if (D_800E9780[t] < 0xFFFC03FC) {
                    if (p->speed < D_800F7D28[t].speed) {
                        D_800F7D28[t].speed = p->speed;
                    }
                }
            }
        }
    } else if (d < 0x500) {
        if (opponent_can_be_held_off(t, 0) == 1) {
            if (angle_sub_signed(p->unk0A, D_800F9560[t]) > 0) {
                if ((u32)angle_diff((s16)(p->unk0A - 0x400), D_800F7D28[t].heading) < 0x400) {
                    D_800F7D28[t].speed = 0;
                    r = obj_dist_to_point(p, D_800F7D28[t].pos[0], D_800F7D28[t].pos[1]) + 0x1B4E8;
                    point_at_angle_from_obj(p, angle_between_objects(p, t), r, D_800F7D28[t].pos);
                }
            } else {
                if ((u32)angle_diff((s16)(p->unk0A + 0x400), D_800F7D28[t].heading) < 0x400) {
                    D_800F7D28[t].speed = 0;
                    r = obj_dist_to_point(p, D_800F7D28[t].pos[0], D_800F7D28[t].pos[1]) + 0x1B4E8;
                    point_at_angle_from_obj(p, angle_between_objects(p, t), r, D_800F7D28[t].pos);
                }
            }
        }
    } else {
        if (opponent_can_be_held_off(t, 0) == 1) {
            if (angle_sub_signed(p->unk0A, D_800F9560[t]) > 0) {
                anim = 0x25;
            }
            if ((u32)angle_diff(p->unk0A, D_800F7D28[t].heading) >= 0x38F) {
                D_800F7D28[t].speed = 0;
                r = obj_dist_to_point(p, D_800F7D28[t].pos[0], D_800F7D28[t].pos[1]) + 0x369D0;
                point_at_angle_from_obj(p, angle_between_objects(p, t), r, D_800F7D28[t].pos);
            }
        }
    }
    p->accel = p->unk48;
    p->unk2C = p->unk4C;
    p->heading = p->spin = h;
    obj_anim_change(p, id, anim, 0x199, 0xE3, run_anim_start_frame(p, 0));
    dribble_push_ball_ahead(p, id, h, 8, 0x1CCC, 0x28F5C);
    dribble_follow_through(p, id, 1, h, a, 8, 1);
}
