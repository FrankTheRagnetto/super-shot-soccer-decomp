/* shotfx_run_band_draw - Draws, each frame, the upright band as tall as the player that follows the path he has just run (special moves 11, 12 and 28), and says when it is finished. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0; u16 clut;
    s16 x1, y1;
    u8 u1, v1; u16 tpage;
    s16 x2, y2;
    u8 u2, v2; u16 pad1;
    s16 x3, y3;
    u8 u3, v3; u16 pad2;
} POLY_FT4;
typedef struct {
    u32 attribute;
    s16 x, y;
    u16 w, h;
    u16 tpage;
    u8 u, v;
    s16 cx, cy;
    u8 r, g, b;
    s16 mx, my;
    s16 scalex, scaley;
    s32 rotate;
} GsSPRITE;
typedef struct { u32 addr: 24; u32 len: 8; u8 r0, g0, b0, code; } P_TAG;
#define addPrim(ot, p) (((P_TAG *)(p))->addr = ((P_TAG *)(ot))->addr, ((P_TAG *)(ot))->addr = (u32)(p))
typedef struct { u8 data[0x14]; } SpriteFrame;
typedef struct { u16 a; u16 b; u16 frame; u8 col; u8 pad7; } Ent;
typedef struct Obj {
    u8 pad0[8];
    u16 f8;
    u8 padA[0x18 - 0xA];
    s32 x, y, z;
    u8 pad24[0x64 - 0x24];
    s32 f64;
    u8 pad68[0x100 - 0x68];
} Obj;
typedef struct {
    MATRIX *m0;
    MATRIX *m1;
    MATRIX *m2;
    SVECTOR *rot;
    VECTOR *out;
    POLY_FT4 p[2][15];
    MATRIX m;
    VECTOR a;
    VECTOR b;
    u8 pad504[0x524 - 0x504];
    VECTOR v;
    VECTOR w[15];
    u16 x624;
    u8 x626;
} Work;

extern Ent D_800D4B8C[];
extern SpriteFrame D_800D5CC8[];
extern Obj D_800F7D28[];
extern u32 D_800ECE78[][0x800];
extern s32 D_800E9628;
extern s32 D_800F0FA8;
extern MATRIX D_800FBE18;
void func_80059E9C();
int func_80075D48();
void func_80075EBC();
void RotMatrixYXZ_gte();
void func_80075F1C();
void func_80075DB8();
void func_80075E38();
int func_8005A374();
int func_800598AC(u8);
void func_8005982C(u16 *, u8);

s32 func_8006365C(Work *w, u8 arg1, u8 arg2) {
    GsSPRITE sp;
    VECTOR t;
    s16 pos[4][3];
    Ent *e;
    Obj *o;
    u32 *ot;
    s32 i, j;
    s32 z;

    e = &D_800D4B8C[arg1];
    func_80059E9C(&sp, &D_800D5CC8[e->frame], arg2);
    o = &D_800F7D28[w->x626];
    ot = D_800ECE78[D_800E9628];
    if (w->x624 >= e->a + e->b) {
        return 1;
    }
    if (w->x624 >= e->a) {
        w->a.vx = w->v.vx;
        w->a.vy = w->v.vy;
        w->a.vz = w->v.vz;
        w->b = w->a;
        w->b.vy -= func_80075D48(0xFC962, o->f64) >> 12;
    } else {
        w->v.vx = o->x >> 12;
        w->v.vy = -o->z >> 12;
        w->v.vz = o->y >> 12;
        w->w[0].vx = o->x >> 12;
        w->w[0].vy = -o->z >> 12;
        w->w[0].vz = o->y >> 12;
        for (i = 1; i < 15; i++) {
            w->w[i] = w->w[0];
        }
        func_8005982C(&w->x624, arg2);
        return 0;
    }
    *(VECTOR *)w->m2 = w->a;
    w->rot->vx = 0;
    w->rot->vy = o->f8;
    w->rot->vz = 0;
    func_80075EBC(w->m0, w->m2);
    RotMatrixYXZ_gte(w->rot, w->m0);
    *w->m2 = w->m;
    t.vx = 0;
    t.vy = 0;
    t.vz = 10;
    func_80075EBC(w->m2, &t);
    func_80075F1C(w->m0, w->m2, w->m0);
    func_80075F1C(&D_800FBE18, w->m0, w->m0);
    func_80075DB8(w->m0, w->out);
    func_80075E38(w->out, pos[0], D_800F0FA8);
    *(VECTOR *)w->m2 = w->b;
    w->rot->vx = 0;
    w->rot->vy = o->f8;
    w->rot->vz = 0;
    func_80075EBC(w->m0, w->m2);
    RotMatrixYXZ_gte(w->rot, w->m0);
    *w->m2 = w->m;
    t.vx = 0;
    t.vy = 0;
    t.vz = 10;
    func_80075EBC(w->m2, &t);
    func_80075F1C(w->m0, w->m2, w->m0);
    func_80075F1C(&D_800FBE18, w->m0, w->m0);
    func_80075DB8(w->m0, w->out);
    func_80075E38(w->out, pos[1], D_800F0FA8);
    *w->m1 = D_800FBE18;
    for (i = 0; i < 15; i++) {
        *(VECTOR *)w->m2 = w->w[i];
        *w->m0 = w->m;
        func_80075EBC(w->m0, w->m2);
        func_80075F1C(&D_800FBE18, w->m0, w->m0);
        func_80075DB8(w->m0, w->out);
        func_80075E38(w->out, pos[2], D_800F0FA8);
        *(VECTOR *)w->m2 = w->w[i];
        ((VECTOR *)w->m2)->vy -= func_80075D48(0xFC962, o->f64) >> 12;
        *w->m0 = w->m;
        func_80075EBC(w->m0, w->m2);
        func_80075F1C(&D_800FBE18, w->m0, w->m0);
        func_80075DB8(w->m0, w->out);
        func_80075E38(w->out, pos[3], D_800F0FA8);
        if (w->x624 - e->a < 15) {
            if (w->x624 - e->a >= i) {
                w->p[D_800E9628][i].u0 = w->p[D_800E9628][i].u1 = sp.u + (sp.w - 1) * (w->x624 - e->a - i + 1) / 15;
                w->p[D_800E9628][i].u2 = w->p[D_800E9628][i].u3 = sp.u + (sp.w - 1) * (w->x624 - e->a - i) / 15;
            }
        } else {
            w->p[D_800E9628][i].u0 = w->p[D_800E9628][i].u1 = sp.u + (sp.w - 1) * (15 - i) / 15;
            w->p[D_800E9628][i].u2 = w->p[D_800E9628][i].u3 = sp.u + (sp.w - 1) * (14 - i) / 15;
        }
        if (func_8005A374(pos)) {
            w->p[D_800E9628][i].x0 = pos[0][0];
            w->p[D_800E9628][i].y0 = pos[0][1];
            w->p[D_800E9628][i].x1 = pos[1][0];
            w->p[D_800E9628][i].y1 = pos[1][1];
            w->p[D_800E9628][i].x2 = pos[2][0];
            w->p[D_800E9628][i].y2 = pos[2][1];
            w->p[D_800E9628][i].x3 = pos[3][0];
            w->p[D_800E9628][i].y3 = pos[3][1];
            z = pos[0][2] >> 5;
            if (z >= 0) {
                addPrim(ot + z, &w->p[D_800E9628][i]);
            }
        }
        for (j = 0; j < 3; j++) {
            pos[0][j] = pos[2][j];
            pos[1][j] = pos[3][j];
        }
    }
    if (func_800598AC(arg2) == 0) {
        for (i = 14; i > 0; i--) {
            w->w[i] = w->w[i - 1];
        }
        w->w[0] = w->a;
        w->v.vx = o->x >> 12;
        w->v.vy = -o->z >> 12;
        w->v.vz = o->y >> 12;
    }
    func_8005982C(&w->x624, arg2);
    return 0;
}
