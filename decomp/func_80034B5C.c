/* tackle_from_side - A defender challenging the ball carrier from the side runs shoulder to shoulder with him for 11 frames, then, if still close, wins the ball (the carrier is knocked down) or misses and falls himself, by a dice roll of his tackling against the carrier's ball keeping. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s32 x; s32 y; } V2;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;
    s16 spin;
    u8  pad08[0x30 - 0x08];
    s32 speed;
    s32 accel;
    u8  pad38[0x6E - 0x38];
    u16 unk6E;
    u8  pad70[0x100 - 0x70];
} Obj;

extern Obj D_800F7D28[];
extern u8 D_800F0F42;
extern s16 D_800F9560[];
extern u8 D_800F0EE5;
extern u32 D_800EC598[][22];

int func_8004CB70();
int func_8004E038();
int func_8001C3F0();
int func_8004B680();
int func_8004B5D0();
int func_8004CB38();
int func_8004B600();
int func_800149AC();
int func_80034AAC();
int func_80035DBC();
int func_80045C30();
int func_800366AC();
int func_8004B974();

void func_80034B5C(Obj *o, u8 p) {
    V2 pt;
    u8 t;
    s32 side;
    u8 n;
    s32 h;
    s32 q;
    s32 i;
    s32 g;
    s32 m;
    s16 off;
    s32 v;
    u16 k;
    s32 sp;

    t = D_800F0EE5;
    side = func_8004CB70(D_800F7D28[D_800F0F42].spin, D_800F9560[p]) < 0;
    n = func_8004E038(o, side) + side;
    if ((D_800F7D28[D_800F0F42].unk6E & 0xFFFE) == 0x38 || (D_800F7D28[D_800F0F42].unk6E & 0xFFFE) == 0x2C) {
        func_8001C3F0(o, p, 0x3E, 0x1C0, 0xE3, n);
    } else {
        func_8001C3F0(o, p, 0x3C, 0x180, 0xE3, n);
    }
    q = (s16)func_8004CB38(o->spin, D_800F7D28[t].spin);
    o->spin = D_800F7D28[D_800F0F42].spin;
    k = D_800F7D28[D_800F0F42].heading;
    o->heading = k;
    sp = D_800F7D28[D_800F0F42].speed;
    h = (s16)k;
    o->accel = 0;
    o->speed = sp;
    m = sp / 16;
    off = -0x2AA;
    if (side == 0) {
        off = 0x2AA;
    }
    for (i = 0; i < 11 && D_800F0EE5 == t; i++) {
        func_8004B680(&D_800F7D28[t], (s16)(off + D_800F7D28[t].spin), 0x28F5C, &pt);
        g = func_8004B5D0(o, pt.x, pt.y);
        if ((u32)func_8004CB38(g, o->spin) < 0x400) {
            o->heading = g;
            if ((u32)func_8004B600(o, pt.x, pt.y) >= 0x2DA) {
                o->accel = m;
            } else {
                o->accel = 0;
            }
        } else {
            o->heading = h;
            o->accel = -m;
        }
        func_800149AC(1);
    }
    if (i >= 11 && D_800EC598[p][t] < 0xA290) {
        if (q < 0x355) {
            v = 0x999;
        } else if (q < 0x4AA) {
            v = 0xCCC;
        } else {
            v = 0x1000;
        }
        if (func_80034AAC(p, t, v) == 0) {
            if (side == 0) {
                g = (s16)(o->spin - 0x155);
            } else {
                g = (s16)(o->spin + 0x155);
            }
            func_80035DBC(p, t, g & 0xFFF, 1, 0);
            func_80045C30(p);
        } else {
            if (side == 0) {
                g = (s16)(o->spin + 0x200);
            } else {
                g = (s16)(o->spin - 0x200);
            }
            func_800366AC(o, p, g);
        }
    } else {
        func_8004B974(o, p);
    }
}
