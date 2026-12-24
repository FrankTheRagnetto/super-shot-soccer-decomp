/* loose_ball_meeting_point - Works out where a player should run to meet a loose ball: a spot on its predicted path that he can reach in time and where the ball is low enough, otherwise where the ball will end up. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y; } Vec2;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 spin;
    u8  pad08[0x18 - 0x08];
    s32 x; s32 y; s32 z; s32 vz; s32 gravity; s32 unk2C; s32 speed;
    u8  pad34[0x54 - 0x34];
    s32 unk54;
    u8  pad58[0x64 - 0x58];
    s32 unk64;
    u8  pad68[0x6C - 0x68];
    u16 unk6C;
    u8  pad6E[0x8C - 0x6E];
    s32 unk8C; s32 unk90;
    u8  pad94[0x100 - 0x94];
} Obj;
typedef struct TrailPoint { s32 x; s32 y; s32 z; s32 w; } TrailPoint;
extern Obj D_800F7D28[24];
extern u16 D_800E9750[];
extern u32 D_800F0FB8[];
extern TrailPoint D_800F7918[48];
u16 func_8004CB38(s16, s16);
s32 SquareRoot0_v3(s32);
s32 func_80075D48(s32, s32);

Vec2 func_800440B8(Obj *arg1, u8 arg2) {
    Vec2 pt;
    s32 n;
    s16 diff;
    s32 px;
    s32 py;
    s32 r;
    s32 lim;
    s32 i;
    s32 dx;
    s32 dy;
    s32 rr;
    TrailPoint *tp;
    s32 tx;
    s32 ty;

    pt.x = D_800F7D28[23].unk8C;
    pt.y = D_800F7D28[23].unk90;
    n = D_800F7D28[23].unk6C;
    diff = func_8004CB38(D_800F7D28[23].heading, D_800E9750[arg2]);
    if (n == 0 && D_800F7D28[23].speed == 0) {
        pt.x = D_800F7D28[23].x;
        pt.y = D_800F7D28[23].y;
    } else if (diff > 0x400 && n >= 8) {
        if ((SquareRoot0_v3(D_800F0FB8[arg2]) << 12) / n < arg1->unk54 && n < 0x30) {
            px = arg1->x;
            py = arg1->y;
            r = arg1->unk54 * (n - 4);
            lim = func_80075D48(0xBF258, arg1->unk64);
            for (i = n; i >= 0; i--) {
                tp = &D_800F7918[i];
                if (tp->z < lim) {
                    dx = (px - tp->x) >> 12;
                    dy = (py - tp->y) >> 12;
                    rr = r >> 12;
                    if (dx * dx + dy * dy < rr * rr) {
                        pt.x = tp->x;
                        pt.y = tp->y;
                    }
                }
                r -= arg1->unk54;
            }
        }
    } else if (n < 0x30) {
        r = arg1->unk54;
        px = arg1->x;
        py = arg1->y;
        pt.x = D_800F7918[47].x;
        pt.y = D_800F7918[47].y;
        lim = func_80075D48(0xBF258, arg1->unk64);
        i = 0;
        do {
            if (D_800F7918[i].z < lim) {
                tx = D_800F7918[i].x;
                dx = (px - tx) >> 12;
                ty = D_800F7918[i].y;
                dy = (py - ty) >> 12;
                rr = r >> 12;
                if (dx * dx + dy * dy < rr * rr) {
                    pt.x = tx;
                    pt.y = ty;
                    break;
                }
            }
            i++;
            r += arg1->unk54;
        } while (i < 0x30);
    }
    return pt;
}
