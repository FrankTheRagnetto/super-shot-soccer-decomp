/* fx_ground_streak_init - Prepares the long streak that the ball leaves on the grass during special-shot kinds 0, 7 and 18: gives its 30 pieces their pictures (a special one for the newest piece) and empties it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;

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
    POLY_FT4 p[2][2];
    s32 unkA0;
} Elem70E9C;

typedef struct {
    u8 pad0[0x18];
    MATRIX mat;
    Elem70E9C e[30];
    u8 pad1370[0x159E - 0x1370];
    s16 unk159E;
    u8 unk15A0;
    u8 unk15A1;
} Obj70E9C;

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

typedef struct { u8 pad[6]; u16 v3; u16 v4; u8 padA[4]; } SprDef;
typedef struct { u8 pad[0x14]; } Tbl5CC8;

extern SprDef D_800D5664[];
extern Tbl5CC8 D_800D5CC8[];

int func_80059E9C();
int func_800AACD8();
int func_800AAC88();
u16 func_800AABC8();
u16 func_800AAC08();
int func_800A0F88();

void func_80070E9C(Obj70E9C *arg0, s32 arg1, u8 arg2, u8 arg3) {
    GsSPRITE spr;
    s32 i;
    s32 j;
    s32 k;
    SprDef *d;
    Elem70E9C *e;
    MATRIX *m;

    d = (SprDef *)(arg2 * 14 + (u8 *)D_800D5664);
    for (i = 0, e = arg0->e; i < 30; i++, e++) {
        if (i == 0) {
            func_80059E9C(&spr, &D_800D5CC8[d->v4], arg3);
        } else if (i == 1) {
            func_80059E9C(&spr, &D_800D5CC8[d->v3], arg3);
        }
        m = &arg0->mat;
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 2; k++) {
                func_800AACD8(&e->p[k][j]);
                func_800AAC88(&e->p[k][j], 0);
                e->p[k][j].u0 = e->p[k][j].u1 = spr.u + spr.w - 1;
                e->p[k][j].u2 = e->p[k][j].u3 = spr.u;
                e->p[k][j].v0 = e->p[k][j].v2 = spr.v + (spr.h >> 1);
                e->p[k][j].v1 = e->p[k][j].v3 = spr.v + j * (spr.h - 1);
                if (arg3 == 1) {
                    e->p[k][j].tpage = func_800AABC8((spr.attribute >> 24) & 3, 1, 0x300, 0x100);
                    e->p[k][j].clut = func_800AAC08(spr.cx, spr.cy);
                } else {
                    e->p[k][j].tpage = func_800AABC8((spr.attribute >> 24) & 3, 1, 0x340, 0x100);
                    e->p[k][j].clut = func_800AAC08(spr.cx, spr.cy);
                }
            }
        }
    }
    arg0->unk15A1 = 0;
    arg0->unk159E = 0;
    arg0->unk15A0 = 0;
    func_800A0F88(m, 0, 0x20);
    for (i = 0; i < 3; i++) {
        m->m[i][i] = 0x1000;
    }
}
