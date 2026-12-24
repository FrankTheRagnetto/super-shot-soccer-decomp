/* ball_trap_move_pick - Checks whether a player can bring the loose ball under control and picks the best trapping move for where it will be; if no move fits but the ball is right at his feet it can bounce off him. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u16 flags;      /* 0x00 */
    u8 b2;          /* 0x02 */
    u8 pad03;
    s16 u4;         /* 0x04 */
    u8 pad06[4];
    s16 uA;         /* 0x0A */
    u8 pad0C[0x14];
    s32 u20;        /* 0x20 */
    u8 pad24[0xC];
    s32 u30;        /* 0x30 */
    u8 pad34[0x3A];
    u16 u6E;        /* 0x6E */
    u8 pad70[0x12];
    s16 u82;        /* 0x82 */
    u8 pad84[8];
    s32 u8C;        /* 0x8C */
    s32 u90;        /* 0x90 */
    s32 u94;        /* 0x94 */
    u8 pad98[0x25];
    u8 uBD;         /* 0xBD */
    u8 padBE[2];
    u8 uC0;         /* 0xC0 */
    u8 uC1;         /* 0xC1 */
    u8 uC2;         /* 0xC2 */
    u8 padC3[0x3D];
} Obj;
typedef struct { s32 x; s32 z; s32 h; s32 pad; } TrailPoint;
typedef struct { u8 a; u8 pad[19]; } T20;

extern TrailPoint D_800F7918[];
extern Obj D_800F7D28[];
extern u32 D_800E9780[];
extern u8 D_800FC1E8[];
extern T20 D_800D1A4C[];
extern T20 D_800D172C[];
extern T20 D_800D18BC[];
u16 func_8004CB38(s16, s16);
s32 func_80050024(Obj *, u8);
s16 func_8005141C();
u8 func_80074FF8(void);
int func_80051160();
int func_8004FDCC(Obj *, u8, u16, s32, s32);

s32 func_8004FA94(Obj *o, u8 id, s32 arg2) {
    s16 a;
    s16 b;
    s32 r;
    s32 d;
    T20 *t;
    u8 kind;
    u8 best;
    u8 idx;
    u16 i;
    u8 v;

    if ((o->flags & 0xA000) != 0x8000) {
        return -1;
    }
    if (o->b2 >= 0x13) {
        return -1;
    }
    if (o->uBD != 0) {
        return -1;
    }
    if (D_800E9780[id] > 0x555552) {
        return -1;
    }
    if (D_800F7D28[23].u30 <= 0x77FFF) {
        a = o->u4;
        b = func_8005141C(o, id);
        if (o->u6E >= 0x24 && o->u6E < 0x70) {
            if ((s16)func_8004CB38(o->uA, a) > 0x200) {
                a = o->uA;
            }
            d = o->u30;
            if (d < 0xA000) {
                d = 0xA000;
            }
            r = func_80051160(o, a, d);
            t = D_800D1A4C;
            kind = 2;
        } else {
            r = func_80051160(o, a, 0);
            if ((s16)func_8004CB38(b, o->uA) < 0x200) {
                t = D_800D172C;
                kind = 0;
            } else {
                t = D_800D18BC;
                kind = 1;
            }
        }
        best = 0x63;
        if (r != 0) {
            idx = 0;
            for (i = 5; i < 9; i++) {
                v = D_800FC1E8[i];
                if (v < 0x63 && t[v].a < 0x64) {
                    if (v < best) {
                        best = v;
                        idx = i;
                    } else if (best == v) {
                        idx = i;
                    }
                }
            }
            if (best < 0x63) {
                o->uC1 = idx + 1;
                o->uC0 = best;
                o->uC2 = kind;
                o->u82 = b;
                o->u8C = D_800F7918[idx].x;
                o->u90 = D_800F7918[idx].z;
                o->u94 = D_800F7918[idx].h;
                return 0;
            }
        }
        if (arg2 == 1 && func_80050024(o, id) == arg2) {
            d = D_800F7D28[23].u20;
            if (d < 0) {
                d = 0;
            }
            if (d > 0x111110) {
                d = 0x111110;
            }
            func_8004FDCC(o, id, ((d >> 14) + 0x80) * 16, 1, arg2);
            return -1;
        }
        return -1;
    }
    if (arg2 == 1) {
        r = func_80050024(o, id);
        if (r == arg2) {
            func_8004FDCC(o, id, (func_80074FF8() + 0x100) * 4, 1, r);
        }
    }
    return -1;
}
