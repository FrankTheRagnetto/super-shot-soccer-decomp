/* shotfx_run_band_init - Prepares the upright band of 15 slices, as tall as the player, that will trail behind him as he runs during special moves 11, 12 and 28. */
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
typedef struct { u8 data[0x14]; } SpriteFrame;
typedef struct { u8 pad[4]; u16 frame; u8 col; u8 pad7; } Ent;
typedef struct Obj {
    u8 pad[0x18];
    s32 x, y, z;
    u8 pad24[0x100 - 0x24];
} Obj;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct {
    u8 pad[0x14];
    POLY_FT4 p[2][15];
    MATRIX m;
    u8 pad4E4[0x524 - 0x4E4];
    VECTOR v;
    VECTOR w[15];
    u16 x624;
    u8 x626;
} Work;

extern Ent D_800D4B8C[];
extern SpriteFrame D_800D5CC8[];
extern Obj D_800F7D28[];
void func_80059E9C();
void func_800AACD8();
void func_800AAC88();
int func_800AABC8();
int func_800AAC08();
void func_800A0F88();

void func_80063374(Work *arg0, u16 arg1, u8 arg2, u8 arg3) {
    GsSPRITE sp;
    s32 i, k;
    Ent *e;
    Obj *o;

    e = &D_800D4B8C[arg2];
    o = &D_800F7D28[arg0->x626];
    func_80059E9C(&sp, &D_800D5CC8[e->frame], arg3);
    for (i = 0; i < 2; i++) {
        for (k = 0; k < 15; k++) {
            func_800AACD8(&arg0->p[i][k]);
            func_800AAC88(&arg0->p[i][k], 1);
            arg0->p[i][k].r0 = arg0->p[i][k].g0 = arg0->p[i][k].b0 = e->col;
            arg0->p[i][k].u0 = arg0->p[i][k].u1 = sp.u + ((sp.w - 1) * (16 - k)) / 15;
            arg0->p[i][k].u2 = arg0->p[i][k].u3 = sp.u + ((sp.w - 1) * (15 - k)) / 15;
            arg0->p[i][k].v0 = arg0->p[i][k].v2 = sp.v + sp.h - 1;
            arg0->p[i][k].v1 = arg0->p[i][k].v3 = sp.v;
            if (arg3 == 1) {
                arg0->p[i][k].tpage = func_800AABC8((sp.attribute >> 24) & 3, 1, 0x300, 0x100);
                arg0->p[i][k].clut = func_800AAC08(sp.cx, sp.cy);
            } else {
                arg0->p[i][k].tpage = func_800AABC8((sp.attribute >> 24) & 3, 1, 0x340, 0x100);
                arg0->p[i][k].clut = func_800AAC08(sp.cx, sp.cy);
            }
        }
    }
    arg0->v.vx = o->x >> 12;
    arg0->v.vy = -o->z >> 12;
    arg0->v.vz = o->y >> 12;
    for (i = 1; i < 15; i++) {
        arg0->w[i] = arg0->w[0];
    }
    func_800A0F88(&arg0->m, 0, 0x20);
    for (i = 0; i < 3; i++) {
        arg0->m.m[i][i] = 0x1000;
    }
    arg0->x624 = arg1;
}
