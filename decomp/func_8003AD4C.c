/* set_piece_run_up_and_kick - Makes the taker of a corner, free kick or penalty run up to the ball and kick it as chosen (pass, pass into space, charged kick, shot or penalty); holding the button during the run-up adds power. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s32 dist; s16 ofs; u8 n; u8 pad7; u16 frame; u16 padA; } Kick;
typedef struct {
    u16 flags; u16 unk2;
    s16 unk4; s16 unk6; s16 unk8; s16 unkA;
    u8 padC[0xC];
    s32 x, y, z;
    u8 pad24[8];
    s32 unk2C, unk30, unk34;
    u8 pad38[0x33];
    u8 side;
    u8 pad6C[0x14];
    s16 unk80; u16 unk82;
    u8 pad84[8];
    s32 unk8C, unk90;
    u8 pad94[0x2C];
    u8 unkC0;
    u8 padC1[0x3F];
} Obj;
extern Obj D_800F7D28[];
extern s16 D_800F9560[];
extern u32 D_800E9780[];
extern u8 D_800F0F42;
extern Kick D_800D28D8[];
extern Kick D_800D29F8[];
void task_sleep();
void player_anim_start_turned();
void player_anim_start_add_turn();
void player_anim_start();
int anim_length();
int obj_dist2_to_point();
void player_pass_at_restart();
void player_kick_ball();
void player_kick_charged();
int angle_midpoint();
int angle_diff();
void move_to_point_in_frames();
void anim_wait_end(void *);
int fixed_mul();
int rcos_v3();
int rsin();

extern Kick D_800D2A1C[];
extern Kick D_800D2A88[];
extern Kick D_800D2AC4[];
extern u16 D_800F7910[];
extern u16 D_800F77C4[];
extern u16 D_800F7D0C[];
extern u16 D_800F77BC[];
int dist2_to_attacked_goal();
void player_shoot_basic();
void player_shoot();
void shot_power_charge_78f0();
int crowd_react_hush();

void set_piece_run_up_and_kick(Obj *o, u8 id, s16 dir, u16 mode, u8 target)
{
    VECTOR pos;
    s16 ang;
    u16 frame;
    s32 side;
    u8 btn;
    s16 b;
    s32 held;
    u8 k;
    u8 cnt;
    s32 n;
    s32 r;
    Kick *d;
    s32 ofs;
    u8 len;
    s32 dist;
    s32 a;
    u16 c;
    s16 t;

    side = o->side;
    if (side == 0) {
        ang = D_800F9560[id];
    } else {
        ang = -D_800F9560[id];
    }
    o->unk4 = o->unk6 = dir;
    player_anim_start(o, id, 0x128, 0x100, 0x22, (u8)side);
    o->unk30 = 0;
    o->unk2C = 0x14000;
    o->unk34 = 0x400;
    task_sleep(1);
    if (o->flags & 4) {
        k = o->flags & 3;
        switch (mode & 0xF0) {
        case 0x10:
        case 0x20:
            btn = D_800F7910[k];
            break;
        case 0x30:
            btn = D_800F77C4[k];
            break;
        case 0x40:
        case 0x50:
            btn = D_800F7D0C[k];
            break;
        case 0x60:
            btn = 0;
            break;
        }
        o->unkC0 = 1;
        held = 1;
    } else {
        cnt = o->unkC0;
    }
    while (D_800E9780[id] >= 0x67CA) {
        ang = D_800F9560[id];
        if (D_800E9780[id] > 0x18124) {
            t = angle_diff(dir, ang) >> 1;
            if (side == 0) {
                ang = ang + t;
            } else {
                ang = ang - t;
            }
        }
        o->unk4 = o->unk6 = ang;
        if (o->flags & 4) {
            if (held == 1 && (btn & D_800F77BC[k]) > 0) {
                if ((mode & 0xF0) == 0x40 || (mode & 0xF0) == 0x50) {
                    shot_power_charge_78f0(id);
                }
                o->unkC0++;
            } else {
                held = 0;
            }
        } else if (cnt != 0) {
            cnt--;
            if ((mode & 0xF0) == 0x40 || (mode & 0xF0) == 0x50) {
                shot_power_charge_78f0(id);
            }
        }
        task_sleep(1);
    }
    n = 0;
    switch (mode & 0xF0) {
    case 0x10:
    case 0x20:
        r = obj_dist2_to_point(o, D_800F7D28[target].x, D_800F7D28[target].y);
        if (target > 0x16 || r > 0x718E4) {
            n = 12;
        }
        d = &D_800D28D8[n];
        break;
    case 0x30:
        d = D_800D29F8;
        break;
    case 0x40:
        dist2_to_attacked_goal(o, id);
        d = D_800D2A1C;
        break;
    case 0x50:
        t = o->unk82 & 0xFFF;
        if (t > 0xE00) {
            n = 2;
        } else {
            n = t > 0xA00;
        }
        d = &D_800D2AC4[n];
        break;
    case 0x60:
        crowd_react_hush();
        dist2_to_attacked_goal(o, id);
        d = D_800D2A88;
        break;
    }
    ofs = d->ofs;
    len = d->n;
    frame = d->frame;
    dist = d->dist;
    if (side) {
        ofs = (s16)-ofs;
    }
    a = (s16)angle_midpoint(dir, o->unkA);
    b = (s16)angle_diff(a, o->unkA) / len;
    a += ofs;
    pos.vx = D_800F7D28[23].x + fixed_mul(rsin(a), dist);
    pos.vy = D_800F7D28[23].y + fixed_mul(rcos_v3(a), dist);
    c = ((d->n << 8) + 0x80) / len;
    o->unk34 = -(o->unk30 / 4);
    o->unk6 = dir;
    player_anim_start_turned(o, id, frame, c, b, (u8)side);
    move_to_point_in_frames(o, &pos, len);
    task_sleep(len);
    o->unk34 = -o->unk30 / (u8)(((anim_length(frame) - len) >> 1) + 1);
    D_800F0F42 = id;
    switch (mode & 0xF0) {
    case 0x10:
        player_pass_at_restart(o, id, target, 0, 1);
        break;
    case 0x20:
        player_kick_ball(o, id, dir, 0);
        break;
    case 0x30:
        player_kick_charged(o, id, dir, 4);
        break;
    case 0x40:
        player_shoot_basic(o, id, dir, mode & 0xF);
        break;
    case 0x50:
        player_shoot_basic(o, id, o->unk80, 1);
        break;
    case 0x60:
        player_shoot(o, id, dir, 7);
        break;
    }
    anim_wait_end(o);
    o->unk6 = D_800F9560[id];
    player_anim_start_add_turn(o, id, 0, 0x100, 0xE3, 0);
    task_sleep(4);
}
