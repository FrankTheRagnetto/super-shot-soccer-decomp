/* keeper_first_time_clear - Sends the goalkeeper to meet a loose ball and play it away first time with foot, chest or head, trying the centre of the pitch and then either side. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u16 D_800FB596;
extern u8 D_800F0F42;
extern s32 D_800E9658;
typedef struct { u8 a; u8 b; u16 c; } Res;
int func_8003C8C8(void *, u8, u8, Res *, int);
int func_8003CAD8(void *, u8, Res *, s16);
int func_8003CC98(void *, u8, Res *);
void func_8003CEC8(void *, u8);
void func_8003D5F0(void *, u8);
void func_8003DC1C(void *, u8);
u32 func_8004B55C(void *);
s16 func_8004B5D0(void *, s32, s32);
u8 func_800743DC(void *, u8, s16);
u8 func_80074FF8(void);
s32 func_80079248(u8);
s32 func_80083830(void *, u8, u8, s32);
s32 func_800868AC(u8);
void func_800149AC();
int func_80075D48();
int func_80085478();
int func_8004FDCC();

typedef struct {
    u8 pad0[0x64];
    s32 w64;    /* 0x64 */
    u8 pad68[0x18];
    u16 h80;    /* 0x80 */
    u8 pad82[0x3C];
    u8 bBE;     /* 0xBE */
    u8 padBF;
    u8 bC0;     /* 0xC0 */
    u8 bC1;     /* 0xC1 */
    u8 bC2;     /* 0xC2 */
    u8 padC3[9];
    s32 wCC;    /* 0xCC */
} Obj;

void func_8008518C(Obj *p, u8 id)
{
    s16 ang[3];
    Res res;
    u8 flag;
    s32 x;
    s32 s6;
    s32 s7;
    u8 save;
    u16 i;
    s16 a;
    u8 t;

    func_80075D48(0x199999, p->w64);
    s6 = func_80083830(p, id, 2, 0x3C);
    x = func_80079248(id);
    save = D_800FB596;
    flag = 0;
    if (func_8004B55C(p) > 0x1210) {
        s7 = -1;
    }
    do {
        func_800149AC(1);
        if (s6 == -1) {
            s6 = func_80083830(p, id, 2, 0x3C);
            if (s6 == 0) {
                flag = 0;
                s7 = -1;
            } else if (s7 == 0) {
                flag = 0;
                s7 = -1;
            }
        }
        if (s7 == -1) {
            s7 = func_80085478(p, id, 0x1B4, &flag, x);
        }
        a = func_8004B5D0(p, 0, 0);
        ang[0] = a;
        if (D_800E9658 & 1) {
            ang[1] = a - 0x2AA;
            ang[2] = a + 0x2AA;
        } else {
            ang[1] = a + 0x2AA;
            ang[2] = a - 0x2AA;
        }
        for (i = 0; i < 3; i++) {
            if (func_8003CAD8(p, id, &res, ang[i]) == 0) {
                p->bC0 = res.a;
                p->bC1 = res.b;
                p->h80 = res.c;
                func_8003D5F0(p, id);
                return;
            }
            if (i == 0) {
                if (func_8003CC98(p, id, &res) == 0) {
                    p->bC0 = res.a;
                    p->bC1 = res.b;
                    p->h80 = res.c;
                    func_8003DC1C(p, id);
                    return;
                }
            }
            t = func_800743DC(p, id, ang[i]);
            if (func_8003C8C8(p, id, t, &res, 0xB33) == 0) {
                p->bC2 = t;
                p->wCC = 0;
                p->bC0 = res.a;
                p->bC1 = res.b;
                p->h80 = res.c;
                func_8003CEC8(p, id);
                return;
            }
        }
        if (p->bBE != 0) {
            func_8004FDCC(p, id, (u16)((func_80074FF8() + 0x100) * 4), 0, 0);
        }
    } while (func_800868AC(id) == 0 && D_800F0F42 >= 0x17 && save == D_800FB596);
}
