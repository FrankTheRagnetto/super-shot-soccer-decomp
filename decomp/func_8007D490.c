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

s16 func_8004B5D0(void *, s32, s32);
s32 func_8004B600(void *, s32, s32);
s32 func_8004B634(void *, s32, s32);
int func_8004CB38();
s32 func_8007D02C(u8);
int func_8007D194();
s32 func_8007D260(s32, s32, s32);
void func_8007DD14(s32);
void func_8007DDC0(s32);
int func_80075D9C();
int func_80075D48();
int rsin();
int rcos_v3();
int SquareRoot0_v3();

void func_8007D490(u8 arg0, s32 arg1, s32 arg2) {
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
    dir = func_8004B5D0(&D_800F7D28[23], x, y);
    dist = func_8004B634(&D_800F7D28[23], x, y);
    ang = func_8007D02C(arg0);
    if (arg1 < 0x10000) {
        if (dist > 0xFFFFFB) {
            dist = 0xFFFFFB;
        }
        D_800F7D28[23].unk6C = func_80075D9C(dist >> 12, (dist + 0x6AAAA8) / 221184);
        dist = 0x1000;
    } else {
        dist = func_8007D260(func_8007D194(dist, dir, ang, arg2), arg1, arg2);
        sp = arg1;
        if (sp > 0x2E000) {
            sp = 0x2E000;
        }
        D_800F7D28[23].unk6C = func_80075D9C(dist, sp) + 7;
    }
    a = func_80075D48(rsin(ang), dist);
    x -= a;
    r = func_80075D48(rcos_v3(ang), dist);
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
    p[23].heading = func_8004B5D0(&p[23], x, y);
    sq = func_8004B600(&p[23], x, y);
    p[23].unkB8 = sq;
    sq = SquareRoot0_v3(sq) << 12;
    p[23].unk6C += (s16)func_8004CB38(p[arg0].heading, ang) >> 7;
    if (arg2 == 0) {
        func_8007DDC0(sq);
        if (p[23].speed < 0x14000) {
            p[23].speed = 0x14000;
        }
        if (p[23].speed > 0x6E000) {
            p[23].speed = 0x6E000;
        }
        sp = p[23].speed;
        a = p[23].vz * 2;
        v = func_80075D9C(a, p[23].gravity);
        x = v;
        sq = v * sp;
        sp = func_80075D48(sp, 0xC00);
        a = func_80075D48(a, 0x947);
        v = func_80075D9C(a, p[23].gravity);
        x += v;
        sq += v * sp;
        sp = func_80075D48(sp, 0xC00);
        a = func_80075D48(a, 0x947);
        v = func_80075D9C(a, p[23].gravity);
        x += v;
        sq += v * sp;
        sp = func_80075D48(sp, 0xC00);
        a = func_80075D48(a, 0x947);
        v = func_80075D9C(a, p[23].gravity);
        x += v;
        sq += v * sp;
        sp = func_80075D48(sp, 0xC00);
        a = func_80075D48(a, 0x947);
        v = func_80075D9C(a, p[23].gravity);
        x += v;
        sq += v * sp;
        sp = func_80075D48(sp, 0xC00);
        v = func_80075D9C(func_80075D48(a, 0x947), p[23].gravity);
        x += v;
        sq += v * sp;
        a = func_80075D48(rsin(p[23].heading), sq);
        r = func_80075D48(rcos_v3(p[23].heading), sq);
        p[23].unk6C = x;
        p[23].unk8C = p[23].x - a;
        p[23].unk90 = p[23].y - r;
    } else {
        func_8007DD14(sq);
    }
}
