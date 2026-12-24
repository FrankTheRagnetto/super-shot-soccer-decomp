/* freekick_take - Behaviour 12 and 13: the player taking a free kick lines up behind the ball facing the goal, aims, and then passes, plays a long ball, shoots or uses the team's special free kick; the computer picks by distance to the goal and by chance. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u16 flags;      /* 0x00 */
    u16 pad02;
    u16 u4;         /* 0x04 */
    u16 u6;         /* 0x06 */
    u16 pad08;
    u16 uA;         /* 0x0A */
    u8 pad0C[0x30 - 0x0C];
    s32 speed;      /* 0x30 */
    u8 pad34[0x6B - 0x34];
    u8 side;        /* 0x6B */
    u8 pad6C[0x14];
    s16 u80;        /* 0x80 */
    s16 u82;        /* 0x82 */
    u8 pad84[0x3C];
    u8 uC0;         /* 0xC0 */
    u8 padC1[0x100 - 0xC1];
} Obj;

extern Obj D_800F7D28[];
extern Obj D_800F9428;
extern u8 D_800F0F42;
extern s8 D_800ECDC8;
extern s16 D_800F9560[];
extern u32 D_800E9780[];
extern u8 D_800FBE5C;

void func_800149AC(s32);
u8 func_80026070(s16);
s32 func_8002EA64(Obj *);
void func_8003AD4C();
void func_8003B4B8();
s32 func_8003BF44(Obj *, s16);
s32 func_8003C058(Obj *, s16, s32);
u8 func_8003C128(Obj *, u8, u8, u16 *, s16);
void func_8003C7BC(Obj *, u8, s16, s32);
u8 func_80043198(Obj *, u8);
u8 func_80043240(Obj *, u8, u32);
void func_80045078(Obj *, u8, u8);
s16 func_8004B5D0(Obj *, s32, s32);
s16 func_8004B708(Obj *, u8);
s16 func_8004B834(Obj *, u8);
u32 func_8004B908(Obj *, u8);
void func_8004B974(Obj *, u8);
u16 func_8004CB38(s16, s16);
s8 func_8004DB10(Obj *, u8, s32);
s32 func_8004DC8C(Obj *, u8, u16 *);
u16 func_800743DC(Obj *, u8, s16);
u8 func_80074FF8(void);
u8 func_80075118(u8);
s32 func_80075D48(s32, s32);
void func_80076C5C(void);
void func_80077188();
void func_80077194(s16);
s16 func_8007A084(Obj *, u8, s32);
s16 func_8007BA2C(Obj *, u8);
int func_8007C2C4(u8, s32);
void func_800878B4(u8);
void func_800878F0(u8);

void func_8003A228(Obj *o, u8 id) {
    u16 sp18;
    u16 sp1A;
    s32 off;
    s16 ang;
    s16 ang2;
    s32 d;
    u16 st;
    s8 t;
    u16 i;
    u8 r;
    u8 v;
    u8 a;
    u8 b;
    u8 c;
    u8 k;
    s32 y;
    u32 dist;
    u32 best;
    u32 diff;

    D_800F0F42 = 0x17;
    ang = func_8004B834(&D_800F9428, id);
    off = -0x155;
    o->u6 = o->uA = ang;
    o->u80 = 0;
    if (o->side == 0) {
        off = 0x155;
    }
    func_8003C7BC(o, id, ang + off, 0x204188);
    func_8004B974(o, id);
    func_800149AC(1);
    func_80077188(0);
    if (o->flags & 4) {
        for (i = 0; i < 300; i++) {
            if (func_8003BF44(o, 0x31C) == 1 && i > 0xF0) {
                i = 0xF0;
            }
            func_80077194(ang + o->u80);
            func_8003C7BC(o, id, off + (ang + o->u80), 0x204188);
            r = func_8003C128(o, id, 2, &sp18, ang + o->u80);
            if (r != 0) {
                goto done;
            }
            func_800149AC(1);
        }
        r = 3;
    } else {
        func_80077194(ang + o->u80);
        func_8003C7BC(o, id, off + (ang + o->u80), 0x204188);
        while (D_800ECDC8 != 1) {
            func_800149AC(1);
        }
        func_800149AC(func_80075118(0x14) + 10);
        if (func_8004DB10(o, id, 0) == 0) {
            a = 0x7F;
            b = 0;
        } else {
            dist = func_8004B908(o, id);
            if (dist > 0x18773D1) {
                a = 0xB3;
                b = 0x33;
            } else if (dist > 0xDBC1E9) {
                a = 0x7F;
                b = 0x7F;
            } else {
                a = 0x33;
                b = 0xCC;
            }
        }
        v = func_80074FF8();
        if (v < b) {
            r = 4;
        } else if (v < a + b) {
            r = 3;
        } else {
            sp18 = func_800743DC(o, id, ang + o->u80);
            r = 3;
            if (sp18 < 0x17) {
                r = 1;
            }
        }
        switch (r) {
        case 1:
            d = (s16)(func_8004B708(o, sp18) - ang);
            sp1A = func_80075118(2) + 2;
            break;
        case 3:
            ang2 = func_8004B834(o, id);
            st = 0xC;
            if (id < 0xB) {
                st = 1;
            }
            v = func_80074FF8();
            dist = 0x71B8E4;
            if (v < 0x54) {
                dist = 0xFFE001;
            }
            if (v < 0xA8) {
                dist = 0x1C70E39;
            }
            best = -1;
            k = 0x1F;
            for (i = st; i < st + 10; i++) {
                if (func_8004CB38(ang2, D_800F9560[i]) > 0x600) {
                    diff = (dist < D_800E9780[i]) ? D_800E9780[i] - dist : dist - D_800E9780[i];
                    if (diff < best) {
                        best = diff;
                        k = i;
                    }
                }
            }
            if (k < 0x17) {
                d = (s16)(D_800F9560[k] + 0x800);
                d = (s16)(d - ang);
                o->uC0 = func_80043240(o, id, D_800E9780[k]);
            } else {
                t = func_80074FF8();
                t -= 0x80;
                d = t;
                o->uC0 = (func_80074FF8() & 7) + 9;
            }
            sp1A = func_80075118(0xA) + 0xF;
            break;
        case 4:
            v = func_80074FF8();
            y = 0;
            if (v < 0x54) {
                y = 0xFFE17360;
            }
            if (v < 0xA8) {
                y = 0x1E8CA0;
            }
            d = (s16)(func_8004B5D0(o, func_80026070(id) == 0 ? 0xFE400000 : 0x1C00000, y) - ang);
            o->uC0 = func_80043198(o, id);
            sp1A = func_80075118(0xF) + 0xF;
            break;
        }
        while (func_8004DC8C(o, id, &sp1A) != 0) {
            c = func_8003C058(o, 0x31C, d);
            func_80077194(ang + o->u80);
            func_8003C7BC(o, id, off + (ang + o->u80), 0x204188);
            func_800149AC(1);
            if (c == 0) {
                break;
            }
        }
        if (r == 4) {
            func_800878B4(id);
            func_800878F0(id);
        }
        o->u6 = o->u4;
    }
done:
    if (r < 4) {
        func_80076C5C();
    }
    D_800FBE5C = 0xA;
    d = (u16)(ang + o->u80) & 0xFFF;
    switch (r) {
    case 1:
        func_8003AD4C(o, id, func_8007C2C4(sp18, func_80075D48(D_800F7D28[sp18].speed, 0x800)), 0x11, (u8)sp18);
        break;
    case 2:
        func_8003AD4C(o, id, d, 0x21, 0x1F);
        break;
    case 3:
        func_80077188(d);
        func_8007BA2C(o, id);
        func_8003AD4C(o, id, d, 0x31, 0x1F);
        break;
    case 4:
        func_80077188(d);
        func_8007A084(o, id, 1);
        func_8003AD4C(o, id, d, 0x42, 0x1F);
        break;
    case 0x95:
    case 0x96:
    case 0x97:
        func_80045078(o, id, r + 0x80);
        func_80077188(d);
        func_8007A084(o, id, 1);
        func_8003B4B8(o, id, d);
        break;
    }
    o->u4 = o->u6 = D_800F9560[id];
    while (func_8002EA64(o) != 1) {
        func_800149AC(3);
    }
}
