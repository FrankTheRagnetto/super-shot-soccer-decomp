/* ball_pass_aim_and_speed - Prepares a pass to a team-mate: guesses where he will run, aims at the spot ahead of him, and sets the ball's speed, lift, flight time and landing place. */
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
    s16 unk0C;
    u8  pad0E[0x18 - 0x0E];
    s32 x;
    s32 y;
    s32 z;
    s32 vz;
    s32 gravity;
    s32 unk2C;
    s32 speed;
    s32 accel;
    u8  pad38[0x6C - 0x38];
    u16 unk6C;
    u8  pad6E[0x8C - 0x6E];
    s32 unk8C;
    s32 unk90;
    s32 unk94;
    u8  pad98[0xB8 - 0x98];
    s32 unkB8;
    u8  padBC[0x100 - 0xBC];
} Obj;
extern Obj D_800F7D28[24];

s16 angle_from_point(void *, s32, s32);
s32 obj_dist2_to_point(void *, s32, s32);
s32 obj_dist_to_point(void *, s32, s32);
int angle_diff();
s32 receiver_run_heading(u8);
int pass_lead_scale_by_dist_angle();
s32 lead_distance_by_speed(s32, s32, s32);
void ball_set_speed_lift_dist(s32);
void ball_set_speed_lift_scaled(s32);
int div_or_zero();
int fixed_mul();
int rsin();
int rcos_v3();
int SquareRoot0_v3();

void ball_pass_aim_and_speed(u8 arg0, s32 arg1, s32 arg2) {
    Obj *p;
    s32 x;
    s32 y;
    s32 dir;
    s32 dist;
    s32 ang;
    s32 r;
    s32 sq;
    s32 sum;
    s32 d;
    s32 a;
    s32 v;
    s32 sp;

    x = D_800F7D28[arg0].x;
    y = D_800F7D28[arg0].y;
    dir = angle_from_point(&D_800F7D28[23], x, y);
    dist = obj_dist_to_point(&D_800F7D28[23], x, y);
    ang = receiver_run_heading(arg0);
    if (arg1 < 0x10000) {
        if (dist > 0xFFFFFB) {
            dist = 0xFFFFFB;
        }
        D_800F7D28[23].unk6C = div_or_zero(dist >> 12, (dist + 0x6AAAA8) / 221184);
        dist = 0x1000;
    } else {
        dist = lead_distance_by_speed(pass_lead_scale_by_dist_angle(dist, dir, ang, arg2), arg1, arg2);
        sp = arg1;
        if (sp > 0x2E000) {
            sp = 0x2E000;
        }
        D_800F7D28[23].unk6C = div_or_zero(dist, sp) + 7;
    }
    a = fixed_mul(rsin(ang), dist);
    x -= a;
    r = fixed_mul(rcos_v3(ang), dist);
    y -= r;
    if (x > 0x1B77778) {
        x = 0x1B77778;
    } else if (x < -0x1B77778) {
        x = -0x1B77778;
    }
    p = D_800F7D28;
    p[23].unk8C = x;
    p[23].unk90 = y;
    p[23].unk94 = 0;
    p[23].heading = angle_from_point(&p[23], x, y);
    sq = obj_dist2_to_point(&p[23], x, y);
    p[23].unkB8 = sq;
    sq = SquareRoot0_v3(sq) << 12;
    p[23].unk6C += (s16)angle_diff(p[arg0].heading, ang) >> 7;
    if (arg2 == 0) {
        ball_set_speed_lift_scaled(sq);
        if (p[23].speed < 0x14000) {
            p[23].speed = 0x14000;
        }
        if (p[23].speed > 0x6E000) {
            p[23].speed = 0x6E000;
        }
        sp = p[23].speed;
        a = p[23].vz * 2;
        v = div_or_zero(a, p[23].gravity);
        x = v;
        sq = v * sp;
        sp = fixed_mul(sp, 0xC00);
        a = fixed_mul(a, 0x947);
        v = div_or_zero(a, p[23].gravity);
        x += v;
        sq += v * sp;
        sp = fixed_mul(sp, 0xC00);
        a = fixed_mul(a, 0x947);
        v = div_or_zero(a, p[23].gravity);
        x += v;
        sq += v * sp;
        sp = fixed_mul(sp, 0xC00);
        a = fixed_mul(a, 0x947);
        v = div_or_zero(a, p[23].gravity);
        x += v;
        sq += v * sp;
        sp = fixed_mul(sp, 0xC00);
        a = fixed_mul(a, 0x947);
        v = div_or_zero(a, p[23].gravity);
        x += v;
        sq += v * sp;
        sp = fixed_mul(sp, 0xC00);
        v = div_or_zero(fixed_mul(a, 0x947), p[23].gravity);
        x += v;
        sq += v * sp;
        a = fixed_mul(rsin(p[23].heading), sq);
        r = fixed_mul(rcos_v3(p[23].heading), sq);
        p[23].unk6C = x;
        p[23].unk8C = p[23].x - a;
        p[23].unk90 = p[23].y - r;
    } else {
        ball_set_speed_lift_dist(sq);
    }
}
