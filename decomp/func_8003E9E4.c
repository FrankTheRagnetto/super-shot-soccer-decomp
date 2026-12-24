/* human_offball_input - Reads the human player's controller while he does not have the ball: runs him toward a loose ball by himself or where the pad points, and starts a tackle, a block, a special move or a first-time shot, pass or kick when a button asks for it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u16 flags; u8 action; u8 pad3[0x15]; s32 x, y, z; u8 pad24[0xC]; s32 speed; u8 pad34[0x4C];
    s16 unk80; u8 pad82[0x3E]; u8 unkC0, unkC1, unkC2; u8 padC3[6]; u8 unkC9; u8 padCA[2]; s32 unkCC;
    u8 unkD0; u8 padD1[7]; s32 unkD8, unkDC; u8 padE0[0x20];
} Obj;
typedef struct { s32 x, y; } V2;
typedef struct { u8 a, b; s16 c; } T;
extern Obj D_800F7D28[];
extern u16 D_800FB58C, D_800FB536;
extern u8 D_800F0EE5, D_800F0F42, D_800F7C71, D_800F7C5A, D_800F7C5C;
extern s8 D_800FB573;
extern u32 D_800E9780[];
extern s16 D_800F9560[];
extern u16 D_800E9750[];
u8 func_80046804(u8);
u16 func_8004CB38(s16, s16);
void func_800440B8();
s16 func_8004B5D0(void *, s32, s32);
s32 func_8004B634(void *, s32, s32);
int func_8004B7AC();
u8 func_8003E82C();
int func_8003F31C();
void func_80045608();
int func_80040A2C();
u8 func_8003F19C();
int func_8003CC98(void *, u8, T *);
int func_8003CAD8(void *, u8, T *, s32);
int func_8003C8C8(void *, u8, u8, T *, int);
int func_8007BA2C();
int func_8004B7E8();
u8 func_800743DC();
void func_8002E9C0();
void func_800149AC();
void D_80035264();
void D_800344E4();
void D_8003FA58();
void D_80034824();
void func_8003DC1C();
void func_8003CEC8();
void func_8003D5F0();

s32 func_8003E9E4(Obj *o, u8 id, u8 arg2, u8 arg3)
{
    V2 pos;
    T t;
    s32 ret;
    void (*fn)();
    s32 ang;
    u8 act;
    u8 f;
    u8 n;
    u8 lv;
    u8 side;
    s32 c;
    s32 d;
    s32 sp;
    u32 q;
    u8 o1;
    u8 o2;

    ret = 0;
    if (o->action == 0x15 || o->action == 0x1B || func_80046804(id) == 0x13) {
        return 0;
    }
    if (arg3 != 1) {
        if (o->unkD0 != 0) {
            o->unkD0--;
        }
        act = 0;
        f = 0;
        side = id >= 11;
        if ((side << 5) + 6 == D_800FB58C) {
            o->unkD0 = 0;
            act = 1;
        }
        if ((D_800F0EE5 == 0x17 || D_800FB573 == 1) && act == 0) {
            f = 1;
            if (id < 11) {
                n = D_800F7C5C;
            } else {
                n = D_800F7C5A;
            }
            if (n < 23 && D_800E9780[id] < D_800E9780[n]) {
                func_8004CB38(D_800F9560[id], D_800E9750[id]);
                if (ang < 0x5C7) {
                    f = 0;
                }
            }
        }
        lv = 0;
        if (f == 1) {
            func_800440B8(&pos, o, id);
            o->flags |= 0x1000;
            o->unkD8 = pos.x;
            o->unkDC = pos.y;
            o->unk80 = func_8004B5D0(o, pos.x, pos.y);
            d = func_8004B634(o, pos.x, pos.y);
            sp = o->speed;
            if (sp == 0) {
                lv = 1;
            } else {
                if (D_800F7D28[23].speed <= 0x13FFF) {
                    s32 lim = 0x369CF;
                    s32 z;
                    do {
                        z = D_800F7D28[23].z;
                    } while (0);
                    if (z <= lim) {
                        lv = 2;
                        goto set;
                    }
                }
                q = d / sp;
                lv = q > 8;
                if (q > 12) {
                    lv = 2;
                }
            }
        } else {
            s32 k;
            o->flags &= 0xEFFF;
            k = func_8004B7AC(arg2);
            if (k >= 0) {
                lv = func_8003E82C(o, id, k, arg2, act);
            }
        }
set:
        o->unkC9 = lv;
        if (D_800FB536 != 9) {
            goto end;
        }
        if (D_800F0F42 < 23) {
            act = 0x1B;
            c = func_8003F31C(o, id, arg2);
            switch (c) {
            case 1:
                fn = D_80035264;
                ret = 1;
                break;
            case 2:
                fn = D_800344E4;
                ret = 1;
                break;
            case 3:
                fn = D_8003FA58;
                ret = 1;
                break;
            case 0x80 ... 0xFF:
                func_80045608(o, id, c & 0x7F);
                break;
            }
            if (ret == 0 && func_80040A2C(o, id) == 0) {
                fn = D_80034824;
                ret = 1;
            }
            goto done;
        }
    }
    act = 0x15;
    c = func_8003F19C(id, arg2);
    if (c > 0) {
        switch (c) {
        case 1:
            if (func_8003CC98(o, id, &t) == 0) {
                fn = func_8003DC1C;
                ret = 1;
                o->unkC0 = t.a;
                o->unkC1 = t.b;
                o->unk80 = t.c;
            }
            break;
        case 2:
            n = func_800743DC(o, id, func_8004B7E8(o));
            if (func_8003C8C8(o, id, n, &t, 0xB33) == 0) {
                fn = func_8003CEC8;
                ret = 1;
                o->unkC2 = n;
                o->unkCC = 0;
                o->unkC0 = t.a;
                o->unkC1 = t.b;
                o->unk80 = t.c;
            }
            break;
        case 3:
            if (func_8003CAD8(o, id, &t, func_8007BA2C(o, id)) == 0) {
                fn = func_8003D5F0;
                ret = 1;
                o->unkC0 = t.a;
                o->unkC1 = t.b;
                o->unk80 = t.c;
            }
            break;
        case 0x80 ... 0xFF:
            func_80045608(o, id, c & 0x7F);
            break;
        }
    }
done:
    if (ret == 1) {
        if (o->action < 9 || o->action == 0x13 || o->action == 0x14) {
            o->action = act;
            func_8002E9C0(fn, o, id);
            o1 = D_800F0EE5;
            o2 = D_800F7C71;
            func_800149AC(1);
            if (act == 0x15) {
                while (act == o->action && o1 == D_800F0EE5 && o2 == D_800F7C71 && o->unkC1 != 0) {
                    func_800149AC(1);
                }
            } else {
                while (act == o->action && o1 == D_800F0EE5 && o2 == D_800F7C71 && !(o->flags & 0x2000)) {
                    func_800149AC(1);
                }
            }
        } else {
            func_800149AC(1);
        }
    }
end:
    return ret;
}
