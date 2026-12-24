/* shotfx_debris_burst_init - Prepares a burst of 15 small flying bits that spring out from the ball, the shooter or his goalkeeper at the end of most special shots, each with its own random direction, speed and delay. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 spin; s16 unk08; s16 unk0A; s16 unk0C;
    u8 pad0E[0x18 - 0x0E];
    s32 x; s32 y; s32 z; s32 vz; s32 gravity; s32 unk2C; s32 speed; s32 accel;
    u8 pad38[0x100 - 0x38];
} Obj;
extern Obj D_800F7D28[24];
typedef struct { u16 a; u16 lo; u16 hi; u8 idx; u8 mode; } Ent;
typedef struct { s16 a; s16 b; } Pair;
typedef struct { s16 a; u8 b; u8 c; u8 d; u8 pad; } Six;
typedef struct {
    u8 *p;
    u8 pad04[4];
    Pair x08[15];
    u16 x44[15];
    s16 x62[15];
    Six x80[15];
    u8 padDA[2];
    s32 xDC; s32 xE0; s32 xE4;
    u16 xE8; u8 xEA; u8 xEB;
} W;
extern Ent D_800D48D0[];
extern Obj D_800F8828;
extern Obj D_800F9428;
u8 *func_80071C7C();
int func_80075088();
int func_80074FF8();

void func_8005FEF4(W *arg0, u16 arg1, u8 arg2) {
    Ent *e;
    u8 *sp10;
    Obj *o;
    s32 i;

    e = &D_800D48D0[arg2];
    sp10 = func_80071C7C(e->idx);
    if (e->mode != 0) {
        if (e->mode == 1) {
            o = &D_800F7D28[arg0->xEB];
        } else if (arg0->xEB >= 11) {
            o = &D_800F8828;
        } else {
            o = &D_800F7D28[0];
        }
    } else {
        o = &D_800F9428;
    }
    arg0->xE8 = arg1;
    arg0->xEA = 0;
    arg0->xDC = o->x;
    arg0->xE0 = o->y;
    arg0->xE4 = o->z;
    for (i = 0; i < 15; i++) {
        arg0->x08[i].b = func_80075088() & 0xFFF;
        arg0->x08[i].a = 0;
        if (e->hi != 0) {
            arg0->x44[i] = e->lo + func_80075088() % (e->hi - e->lo);
        } else {
            arg0->x44[i] = e->lo;
        }
        if (e->a != 0) {
            arg0->x62[i] = func_80074FF8() % e->a;
        } else {
            arg0->x62[i] = 0;
        }
        arg0->x80[i].b = 0;
        arg0->x80[i].c = *sp10;
        arg0->x80[i].a = 0;
        arg0->x80[i].d = 0;
    }
    {
        u8 *p = arg0->p;
        p[0x16] = 0xFF;
        p[0x15] = 0xFF;
        p[0x14] = 0xFF;
    }
    *(s32 *)(arg0->p + 0x20) = 0x1000;
}
