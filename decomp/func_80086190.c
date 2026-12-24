/* keeper_ball_reach_zones_fill - Looks at the next 20 frames of the ball's predicted flight and marks, for each one, which of the goalkeeper's reach zones the ball will be in (by distance, side and height), then says how many of those moments he could reach. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u8 pad0[4]; s16 heading; u8 pad6[0x100 - 6]; } Obj;
typedef struct { u8 pad0[0x18]; s32 x; s32 y; u8 pad20[0x64 - 0x20]; s32 f64; } Me;
typedef struct { s32 x; s32 y; s32 z; s32 w; } Ent;

extern Obj D_800F7D28[];
extern Ent D_800F7918[];
extern u8 D_800FC1E8[];
extern u8 D_800DCE28[];

s16 func_8004B5D0();
int func_8004CB38();
s32 func_80075D48(s32, s32);
s32 func_80075D64(s32, s32);
int rsin();
int rcos_v3();

u8 func_80086190(Me *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 sy;
    s32 lim;
    u8 count;
    u16 i;
    u32 sq2;
    u32 sq1;
    s32 hi;
    s32 lo;
    u16 ang;
    s32 sx;
    s32 r;
    s32 ex;
    s32 ey;
    s32 dx;
    s32 dy;
    u32 d;
    u8 v;
    s16 a;

    if ((u32)((s16)func_8004CB38(0, D_800F7D28[23].heading) - 0x72) < 0x71C) {
        hi = 0x1BE4B18;
        lo = -0x1BE4B18;
    } else {
        hi = 0x1C00000;
        lo = -0x1C00000;
    }
    sx = func_80075D48(0x1D0369, arg3) >> 12;
    sq1 = sx * sx;
    sx = func_80075D48(0x2AAAA9, arg3) >> 12;
    lim = func_80075D48(0x199999, arg2);
    sq2 = sx * sx;
    for (i = 0; i < 0x30; i++) {
        D_800FC1E8[i] = 99;
    }
    count = 0;
    ang = (D_800F7D28[23].heading + 0x800) & 0xFFF;
    sx = arg0->x - func_80075D48(rsin(ang), 0x28F5C);
    sy = arg0->y - func_80075D48(rcos_v3(ang), 0x28F5C);
    for (i = 0; i < 0x14; i++) {
        r = func_80075D64(D_800F7918[i].z, arg0->f64);
        ex = D_800F7918[i].x;
        if (r < 0x222221 && ex < hi && lo < ex) {
            ey = D_800F7918[i].y;
            dx = (sx - ex) >> 12;
            dy = (sy - ey) >> 12;
            d = dx * dx + dy * dy;
            if (d < sq2) {
                v = 0;
                if (sq1 < d) {
                    v = 0x24;
                }
                if (d > 0x8E81) {
                    v += 0x24;
                }
                if (d > 0x2E69) {
                    v += 0x24;
                }
                a = func_8004CB38(ang, func_8004B5D0(arg0, ex, ey));
                if (a > 0x5C7) {
                    v += 6;
                }
                if (a > 0x400) {
                    v += 6;
                }
                if (a > 0x2AA) {
                    v += 6;
                }
                if (a > 0x238) {
                    v += 6;
                }
                if (a > 0x200) {
                    v += 6;
                }
                if (lim < r) {
                    v++;
                }
                if (r > 0x147AE0) {
                    v++;
                }
                if (r > 0xF5C28) {
                    v++;
                }
                if (r > 0xA3D70) {
                    v++;
                }
                if (r > 0x369D0) {
                    v++;
                }
                if (D_800DCE28[v] < 99) {
                    D_800FC1E8[i] = D_800DCE28[v];
                    count++;
                }
            }
        }
    }
    return count;
}
