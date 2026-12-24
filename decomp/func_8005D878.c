/* shotfx_ball_model_draw - Draws, each frame, a 3D piece on the ball that turns one way or the other during special-shot kind 0, and says when it is finished. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { u8 pad[0xA]; s16 unk0A; u8 pad2[0x18 - 0xC]; s32 x; s32 y; s32 z; } Ball;
typedef struct { MATRIX *m0; MATRIX *m1; s32 unk8; s32 unkC; SVECTOR r; u16 cnt; } Thing;
typedef struct { u16 start; u16 len; u16 mul; s16 z; u8 mode; u8 idx; } Ent10;
typedef struct { s32 a; s32 b; s32 c; s32 d[3]; } Ent18;

extern Ent10 D_800D45E8[];
extern Ent18 D_800EC480[];
extern Ent18 D_800EC4F8[];
extern s32 D_800E9628;
extern u8 D_800ECE78[];
extern MATRIX D_800FBE18;
extern Ball D_800F9428;

int func_80075EBC();
int RotMatrixYXZ_gte();
int func_800A0F88();
int func_80075F1C();
int func_80075ED8();
int func_8001C0D0();
int func_8005982C();
int func_800598AC();

s32 func_8005D878(Thing *p, u8 arg1, u8 arg2) {
    u16 d;
    Ent10 *e;
    Ball *b;
    u8 *buf;
    Ent18 *t;
    MATRIX *pa;
    MATRIX m1;
    MATRIX m2;
    VECTOR v;
    s32 i;

    e = &D_800D45E8[arg1];
    b = &D_800F9428;
    buf = D_800ECE78 + (D_800E9628 << 13);
    if (arg2 == 1) {
        t = &D_800EC480[e->idx];
    } else {
        t = &D_800EC4F8[e->idx];
    }
    if (p->cnt >= e->start + e->len) {
        return 1;
    }
    if (p->cnt > e->start) {
        d = p->cnt - e->start;
    } else if (p->cnt == e->start) {
        d = 0;
    } else {
        func_8005982C(&p->cnt, arg2);
        return 0;
    }
    p->r.vx = 0;
    p->r.vy = b->unk0A;
    if (func_800598AC(arg2) == 0) {
        if (e->mode == 0) {
            p->r.vz = d * e->mul;
        } else if (e->mode == 1) {
            p->r.vz = -(d * e->mul);
        } else {
            p->r.vz = 0;
        }
        p->r.vz = p->r.vz % 0x1000;
    }
    func_800A0F88(p->m0, 0, 0x20);
    pa = &m1;
    func_800A0F88(pa, 0, 0x20);
    func_800A0F88(&m2, 0, 0x20);
    for (i = 0; i < 3; i++) {
        pa->m[i][i] = 0x1000;
        m2.m[i][i] = 0x1000;
        p->m0->m[i][i] = 0x1000;
    }
    v.vx = 0;
    v.vy = 0;
    v.vz = e->z;
    func_80075EBC(&m2, &v);
    v.vx = b->x >> 12;
    v.vy = (-b->z >> 12) - 15;
    v.vz = b->y >> 12;
    func_80075EBC(p->m0, &v);
    RotMatrixYXZ_gte(&p->r, p->m0);
    func_80075F1C(&D_800FBE18, p->m0, p->m0);
    func_80075F1C(p->m0, &m1, p->m0);
    func_80075F1C(p->m0, &m2, p->m0);
    func_80075ED8(p->m0);
    func_8001C0D0(buf, D_800E9628, t->c, 0xB);
    func_8005982C(&p->cnt, arg2);
    return 0;
}
