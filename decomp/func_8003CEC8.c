/* first_time_pass_move_run - Carries out a first-time pass: the player moves or jumps to meet the ball at the chosen moment with the chosen move and passes it on to the team-mate (or into space) without stopping it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s32 vx, vy, vz, pad; } VECTOR;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    u16 heading;
    s16 spin;
    s16 unk08;
    u16 unk0A;
    u8  pad0C[0x18 - 0x0C];
    s32 x;
    s32 y;
    s32 z;
    s32 vz;
    s32 gravity;
    s32 unk2C;
    s32 speed;
    s32 accel;
    u8  pad38[0x64 - 0x38];
    s32 unk64;
    u8  pad68[0x6E - 0x68];
    u16 unk6E;
    u8  unk70;
    u8  pad71[2];
    u8  unk73;
    s16 unk74;
    u8  pad76[0x80 - 0x76];
    u16 unk80;
    u8  pad82[0xBE - 0x82];
    u8  unkBE;
    u8  unkBF;
    u8  shot_power;
    s8  unkC1;
    u8  unkC2;
    u8  padC3[0xCC - 0xC3];
    u32 unkCC;
    u8  padD0[0x100 - 0xD0];
} Obj;

typedef struct {
    u8  unk0;
    u8  pad1;
    u8  unk2;
    u8  pad3;
    s32 unk4;
    s32 unk8;
    s16 unkC;
    u16 unkE;
    u16 unk10;
    u16 pad12;
} ShotEntry;

typedef struct { s32 x, y, z, w; } TrailPoint;

extern u8 D_800F0EE5;
extern u8 D_800F0F42;
extern ShotEntry D_800D1E9C[];
extern ShotEntry D_800D1F64[];
extern ShotEntry D_800D202C[];
typedef struct { s8 kind; u8 b1; u8 b2; u8 pl; u8 b4; u8 b5; } T;
extern T D_80102850[];
extern TrailPoint D_800F7918[];
extern Obj D_800F7D28[];

int func_8004CB70();
u8 func_8004E1D0();
int func_8004CA70();
int func_8004CB38();
int func_80075D48();
int rsin();
int rcos_v3();
int func_8001C3F0();
void func_800149AC();
int func_8004D648();
int func_8004D734();
int func_8003E5F0();
int func_8004C788();
int func_8004B600();
int func_8004D0C8();
int func_8001C598();
int func_8002E960();

void func_8003CEC8(Obj *obj, u8 id) {
    VECTOR off;
    VECTOR pos;
    ShotEntry *e;
    s8 n;
    u8 idx;
    u16 anim;
    u8 tgt;
    u16 angle;
    s32 d;
    u16 kind;
    s32 j;
    u32 flip;
    s16 rot;
    s32 dist;
    s16 dir;
    s16 a;
    s16 b;
    s32 i;
    s32 dx, dy, dz;
    s32 flag;
    u8 k;
    s8 c;
    s32 sum;
    u16 h;
    u16 spd;
    s32 v;
    u8 t;

    if (D_800F0EE5 == id) {
        D_800F0EE5 = 0x17;
    }
    n = obj->unkC1;
    idx = obj->shot_power & 0xF;
    angle = obj->unk80 & 0xFFF;
    tgt = obj->unkC2;
    flip = (u32)func_8004CB70((s16)obj->unk0A, angle) >> 31;
    if (idx == 0) {
        d = func_8004B600(obj, D_800F7D28[tgt].x, D_800F7D28[tgt].y);
        if (tgt < 0x17 || d <= 0x1C6E38) {
            if ((u32)(obj->unk6E - 0x24) < 0x4C) {
                idx = 5;
                t = func_8004E1D0(obj);
                if (flip == 1) {
                    if (t >= 12) {
                        t = t - 12;
                    } else {
                        t = t + 12;
                    }
                }
                if ((u8)(t - 6) < 11) {
                    idx = 6;
                }
            }
        } else {
            idx = 7;
            if ((u32)(obj->unk6E - 0x24) < 0x4C) {
                idx = 8;
                t = func_8004E1D0(obj);
                if (flip == 1) {
                    if (t >= 12) {
                        t = t - 12;
                    } else {
                        t = t + 12;
                    }
                }
                if ((u8)(t - 6) < 11) {
                    idx = 9;
                }
            }
        }
    }
    switch (obj->shot_power >> 4) {
    case 0:
        e = &D_800D1E9C[idx];
        break;
    case 1:
        e = &D_800D1F64[idx];
        break;
    case 2:
        e = &D_800D202C[idx];
        break;
    }
    kind = e->unkE;
    anim = kind;
    rot = e->unkC;
    dist = e->unk8;
    if (flip == 1) {
        anim ^= 1;
        rot = -rot;
        dir = (e->unk10 + angle) & 0xFFF;
    } else {
        dir = (angle - e->unk10) & 0xFFF;
    }
    if (kind == 0xF2 || kind == 0x134) {
        dir = (s16)obj->unk0A;
    }
    a = func_8004CA70(dir, (s16)obj->unk0A);
    b = (s16)func_8004CB38(a, (s16)obj->unk0A) / n;
    sum = a + rot;
    off.vx = func_80075D48(rsin(sum), dist);
    off.vy = func_80075D48(rcos_v3(sum), dist);
    i = n - 1;
    off.vz = func_80075D48(e->unk4, obj->unk64);
    pos.vx = D_800F7918[i].x + off.vx;
    pos.vy = D_800F7918[i].y + off.vy;
    pos.vz = D_800F7918[i].z - off.vz;
    if (pos.vz < 0) {
        pos.vz = 0;
    }
    spd = ((e->unk0 << 8) + 0x80) / n;
    obj->vz = 0;
    obj->gravity = 0x1000;
    obj->accel = -(obj->speed / 4);
    obj->spin = dir;
    func_8001C3F0(obj, id, anim, spd, b, 0);
    if (e->unk2 != 0) {
        while (e->unk2 > obj->unk73) {
            func_800149AC(1);
            if (n >= 2) {
                n--;
            }
        }
        if (n < 2) {
            n = 2;
        }
        func_8004D648(obj, &pos, (u8)n);
    } else {
        func_800149AC(1);
        n = i;
        if (n < 2) {
            n = 2;
        }
        func_8004D734(obj, &pos, (u8)n);
    }
    flag = 0;
    func_800149AC(n);
    dz = D_800F7D28[23].z - off.vz - obj->z;
    dx = (D_800F7D28[23].x + off.vx - obj->x) >> 12;
    dy = (D_800F7D28[23].y + off.vy - obj->y) >> 12;
    if (dz < 0) {
        dz = -dz;
    }
    d = dx * dx + dy * dy;
    if (d < 0x1210 && dz < 0x6D3A0 && D_800F7D28[23].unkCC >= 2) {
        if (func_8003E5F0(id) == -1) {
            return;
        }
        j = id >= 11;
        D_80102850[j].kind = 0;
        D_80102850[j].b1 = 1;
        D_80102850[j].b2 = id;
        D_80102850[j].pl = tgt;
        D_80102850[j].b5 = 0;
        D_80102850[j].b4 = 0;
        func_8004C788(obj, id, tgt, angle, obj->shot_power & 7);
        flag = 1;
    }
    n = -1;
    obj->unk74 = 0x100;
    obj->speed = func_80075D48(obj->speed, 0xC00);
    obj->accel = -(obj->speed / 16);
    if (kind == 0xF2 || kind == 0x134) {
        obj->heading = obj->unk0A;
    }
    func_800149AC(1);
    obj->unkC1 = 0;
    while (!(obj->unk70 & 0x80)) {
        if (--n == 0) {
            obj->speed = func_80075D48(obj->speed, 0xC00);
            obj->accel = -(obj->speed / 16);
        }
        if (!flag && D_800F0F42 == 0x17 && obj->unkBE != 0) {
            func_8004D0C8(obj, id, angle, 1);
            flag = 1;
        }
        func_800149AC(1);
    }
    obj->speed = 0;
    obj->accel = 0;
    func_8001C598(obj, id, 0, 0x100, 0xE3, 0);
    func_8002E960(id);
}
