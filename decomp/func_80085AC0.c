/* keeper_carrier_unmarked_rush_ok - Tells the goalkeeper whether to come out at an opponent with the ball: only when the ball is close and central and no team-mate is covering in that direction, nor any other attacker waiting nearer the goal. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8 pad02[0x18 - 0x02];
    s32 x;
    s32 y;
    u8 pad20[0xD4 - 0x20];
    s8 unkD4;
    u8 unkD5;
    u8 padD6[0x100 - 0xD6];
} Obj;

u16 angle_diff(s16, s16);

extern Obj D_800F7D28[24];
extern u8 D_800F0FA7;
extern u8 D_800F0EE5;
extern u32 D_800E9780[24];
extern s16 D_800F9560[24];

s32 keeper_carrier_unmarked_rush_ok(u8 arg0) {
    Obj *p;
    s32 i;
    s32 bx;
    s32 lim;
    u16 a;
    u16 b;
    s32 by;
    s32 nlim;
    u8 side;
    s16 h;

    bx = D_800F7D28[23].x;
    by = D_800F7D28[23].y;
    lim = p->unkD4 * 0x88888 + 0x555553;
    nlim = -lim;
    if (D_800E9780[arg0] < p->unkD5 * p->unkD5 + 0x1C6E39 && by < lim && nlim < by) {
        if (arg0 < 11) {
            side = D_800F0FA7;
            a = 1;
            b = 12;
        } else {
            a = 12;
            b = 1;
            side = D_800F0FA7 ^ 1;
        }
        h = D_800F9560[arg0];
        if (side == 0) {
            p = &D_800F7D28[a];
            for (i = a; i < a + 10; p++, i = (u16)(i + 1)) {
                if ((p->flags & 0xA000) == 0x8000 && D_800F0EE5 != i && bx < p->x) {
                    if (angle_diff(h, D_800F9560[i]) < 0x2AA) return -1;
                }
            }
            p = &D_800F7D28[b];
            for (i = b; i < b + 10; p++, i = (u16)(i + 1)) {
                if ((p->flags & 0xA000) == 0x8000 && D_800F0EE5 != i && bx < p->x && p->y > -0xB83C10 && p->y < 0xB83C10) return -1;
            }
            return 0;
        } else {
            p = &D_800F7D28[a];
            for (i = a; i < a + 10; p++, i = (u16)(i + 1)) {
                if ((p->flags & 0xA000) == 0x8000 && D_800F0EE5 != i && p->x < bx) {
                    if (angle_diff(h, D_800F9560[i]) < 0x2AA) return -1;
                }
            }
            p = &D_800F7D28[b];
            for (i = b; i < b + 10; p++, i = (u16)(i + 1)) {
                if ((p->flags & 0xA000) == 0x8000 && D_800F0EE5 != i && p->x < bx && p->y > -0xB83C10 && p->y < 0xB83C10) return -1;
            }
            return 0;
        }
    }
    return -1;
}
