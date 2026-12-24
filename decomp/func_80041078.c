/* ai_loose_ball_choose_kick - Decides what a computer player does with a loose ball near him: a special move, a first-time shot, a first-time kick toward the front of the goal, a clearance away from his own goal or a kick straight at the goal, by chances from his team's behaviour record. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u8 D_800F7C5A;
extern u8 D_800F7C5C;
extern u8 D_800F0EE5;
extern u32 D_800E9780[];
extern s16 D_800F9560[];
u8 func_80026070(short);
int func_8003CAD8(void *, u8, u8 *, s16);
int func_8003CC98(void *, u8, u8 *);
u32 func_800415E0(void *, u8, s32);
s32 func_80044038(void *, u8);
u8 func_8004407C(u8, u16);
s16 func_8004B5D0(void *, s32, s32);
s16 func_8004B834(void *, u8);
s16 func_8004B888(void *, u8);
s16 func_8004CB70(s16, s16);
u8 func_80074FF8(void);
s32 func_8007B70C(void *, u8);
int func_80042120();

typedef struct { u8 pad[9]; u8 a; u8 b; u8 c; u8 d; u8 e; u8 pad2[0x12]; } Chances;
typedef struct { u8 x; u8 y; s16 ang; } Target;

u8 func_80041078(u8 *obj, u8 id, Chances *ch)
{
    Chances c;
    Target t;
    u32 r;
    u8 v;
    s16 ang;

    r = func_800415E0(obj, id, 1);
    if (r != 0x6A) {
        return r | 0x80;
    }
    if (D_800E9780[id] > 0x37B951) {
        return 0;
    }
    c.a = ch->a;
    c.b = ch->b;
    c.c = ch->c;
    c.d = ch->d;
    c.e = ch->e;
    if (id < 11) {
        v = D_800F7C5C;
    } else {
        v = D_800F7C5A;
    }
    if (v < 0x17 && D_800E9780[id] > D_800E9780[v]) {
        return 0;
    }
    if (D_800F0EE5 == id) {
        c.a = func_8004407C(c.a, 0x1E);
        c.b = func_8004407C(c.b, 0x1E);
        c.c = func_8004407C(c.c, 0x1E);
        c.d = func_8004407C(c.d, 0x1E);
        c.e = func_8004407C(c.e, 0x1E);
    }
    if (c.a != 0) {
        if (func_80044038(obj, id) == 0) {
            c.a = func_8004407C(c.a, 0xC8);
        }
        if (func_8003CC98(obj, id, &t.x) == 0) {
            ch->a = 0;
            if (func_80074FF8() < c.a) {
                obj[0xC0] = t.x;
                obj[0xC1] = t.y;
                func_80042120(obj, id, 0);
                return 1;
            }
        }
    }
    if (c.e != 0) {
        if (func_8007B70C(obj, id) == 0) {
            ang = *(s16 *)(obj + 6);
        } else {
            if (func_80026070(id) == 0) {
                ang = func_8004B5D0(obj, 0xFEA6D3A6, 0);
            } else {
                ang = func_8004B5D0(obj, 0x01592C5A, 0);
            }
        }
        if (func_8003CAD8(obj, id, &t.x, ang) == 0) {
            ch->e = 0;
            if (func_80074FF8() < c.e) {
                obj[0xC0] = t.x;
                obj[0xC1] = t.y;
                *(s16 *)(obj + 0x80) = t.ang;
                return 2;
            }
        }
    }
    if (c.d != 0) {
        ang = func_8004B888(obj, id) + 0x800;
        if (func_8003CAD8(obj, id, &t.x, ang) != 0) {
            if (func_8004CB70(ang, D_800F9560[id]) > 0) {
                ang = ang + 0x2AA;
            } else {
                ang = ang - 0x2AA;
            }
            if (func_8003CAD8(obj, id, &t.x, ang) != 0) {
                goto next;
            }
        }
        ch->d = 0;
        if (func_80074FF8() < c.d) {
            *(s16 *)(obj + 0x80) = ang;
            obj[0xC0] = t.x;
            obj[0xC1] = t.y;
            return 3;
        }
    }
next:
    if (c.c != 0) {
        if (func_8003CAD8(obj, id, &t.x, func_8004B834(obj, id)) == 0) {
            ch->c = 0;
            if (func_80074FF8() < c.c) {
                obj[0xC0] = t.x;
                obj[0xC1] = t.y;
                *(s16 *)(obj + 0x80) = t.ang;
                return 4;
            }
        }
    }
    return 0;
}
