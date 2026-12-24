/* ball_trap_spots_rate - Looks at where the ball will be in each of the next few frames and rates how well a point just in front of the player's body (moving on with him if he runs) meets it, by distance, side and ball height, so a suitable ball-control move can be picked. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct TrailPoint { s32 x; s32 y; s32 z; s32 w; } TrailPoint;
extern TrailPoint D_800F7918[48];
extern u8 D_800FC1E8[];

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
    u8  pad20[0x64 - 0x20];
    s32 unk64;
} Obj;

int rsin();
int rcos_v3();
int func_80075D48();
int func_80075D64();
int func_8004B5D0();
int func_8004CB38();

u16 func_80051160(Obj *o, s16 ang, s32 k) {
    s32 s;
    s32 c;
    s32 x;
    s32 y;
    s32 dx;
    u16 cnt;
    s32 w;
    s32 dy;
    s32 d;
    s32 ex;
    s32 ey;
    u32 dd;
    s16 a;
    u16 i;
    u8 b;

    s = rsin(ang);
    c = rcos_v3(ang);
    if (k != 0) {
        x = o->x - func_80075D48(s, 0x28F5C);
        y = o->y - func_80075D48(c, 0x28F5C);
        dx = func_80075D48(s, k);
        dy = func_80075D48(c, k);
    } else {
        x = o->x - func_80075D48(s, 0x28F5C);
        y = o->y - func_80075D48(c, 0x28F5C);
        dy = 0;
        dx = 0;
    }
    cnt = 0;
    w = o->unk64;
    i = 0;
    do {
        x -= dx;
        y -= dy;
        b = 99;
        if (i >= 5) {
            d = func_80075D64(D_800F7918[i].z, w);
            if (d < 0xFC962) {
                ex = (x - D_800F7918[i].x) >> 12;
                ey = (y - D_800F7918[i].y) >> 12;
                dd = ex * ex + ey * ey;
                if (dd < 0x4840) {
                    if (dd < 0x640) {
                        b = 0;
                    } else if (dd < 0x2341) {
                        b = 5;
                    } else {
                        a = func_8004CB38(o->unk0A, func_8004B5D0(o, D_800F7918[i].x, D_800F7918[i].y));
                        if (a < 0x1C7) {
                            b = 10;
                        } else if (a >= 0x239 && a < 0x4E3) {
                            b = 15;
                        }
                    }
                    if (b < 16) {
                        if (d > 0xDA740) b++;
                        if (d > 0xA3D70) b++;
                        if (d > 0x51EB8) b++;
                        if (d > 0x28F5C) b++;
                        cnt++;
                    }
                }
            }
        }
        D_800FC1E8[i] = b;
        i++;
    } while (i < 9);
    return cnt;
}
