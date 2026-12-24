/* ball_forecast_rate_touches - Looks at 18 moments of the ball's predicted flight and grades each one for a first-time touch: whether the ball will be within reach, on which side of the player and at what height; tells how many are playable. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct TrailPoint { s32 x; s32 y; s32 z; s32 w; } TrailPoint;
extern TrailPoint D_800F7918[48];
extern u8 D_800FC1E8[];
extern s16 D_800F9560[];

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
int func_8004CB70();

u16 func_8003E308(Obj *o, u8 p, s16 ang, s32 k) {
    s32 side;
    s32 h;
    u16 cnt;
    s32 x;
    s32 y;
    s32 lim;
    s32 d;
    s32 ex;
    s32 ey;
    u32 dd;
    s32 g;
    s32 sd;
    s16 a;
    u16 i;
    u8 b;

    side = 0;
    h = o->unk0A;
    a = func_8004CB38(h, D_800F9560[p]);
    if (a >= 0x200 && a < 0x600) {
        d = func_8004CB70(h, D_800F9560[p]);
        side = 2;
        if (d > 0) {
            side = 1;
        }
    }
    lim = func_80075D48(0x15C28F, k);
    x = o->x - func_80075D48(rsin(ang), 0x44444);
    cnt = 0;
    y = o->y - func_80075D48(rcos_v3(ang), 0x44444);
    i = 6;
    do {
        b = 99;
        d = func_80075D64(D_800F7918[i].z, o->unk64);
        if (d <= lim) {
            ex = (x - D_800F7918[i].x) >> 12;
            ey = (y - D_800F7918[i].y) >> 12;
            dd = ex * ex + ey * ey;
            if (dd < 0x1C639) {
                g = func_8004B5D0(o, D_800F7918[i].x, D_800F7918[i].y);
                sd = side;
                if (side != 0) {
                    if (func_8004CB70(h, g) > 0) {
                        sd = 1;
                    } else {
                        sd = 2;
                    }
                }
                if (side == sd) {
                    a = func_8004CB38(ang, g);
                    if (dd < 0x70E4) {
                        if (a < 0x400) {
                            b = 0;
                        } else {
                            b = 15;
                        }
                    } else if (a < 0x1C7) {
                        b = 5;
                    } else if (a < 0x400) {
                        b = 10;
                    }
                    if (b < 20) {
                        if (d > 0xFC962) b++;
                        if (d > 0xCCCCC) b++;
                        if (d > 0x49BA5) b++;
                        if (d > 0x1B4E8) b++;
                        cnt++;
                    }
                }
            }
        }
        D_800FC1E8[i] = b;
    i++;
    } while (i < 24);
    return cnt;
}
