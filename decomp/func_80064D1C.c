/* shotfx_circling_wall_init - Prepares the 10 upright picture pieces that will rise one after another in a circle around the player during special-shot kind 10, and works out the first point of the circle. */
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
#define setlen(p, _len) (((P_TAG *)(p))->len = (u8)(_len))
#define setcode(p, _code) (((P_TAG *)(p))->code = (u8)(_code))
#define setPolyFT4(p) setlen(p, 9), setcode(p, 0x2c)
typedef struct { u8 data[0x14]; } SpriteFrame;
typedef struct { u8 pad[4]; s16 angle; u8 pad6[2]; u16 radius; u16 frame; u8 padC[4]; } Ent;
typedef struct Obj {
    u8 pad[0xA];
    s16 unk0A;
    u8 padC[0x18 - 0xC];
    s32 x, y, z;
    u8 pad24[0x100 - 0x24];
} Obj;
typedef struct {
    u8 pad[0x14];
    MATRIX m;
    POLY_FT4 p[2][10];
    u8 pad354[0x37C - 0x354];
    s32 x37C, x380, x384;
    u8 pad388[0x46E - 0x388];
    u16 x46E;
    u8 x470, x471, x472;
} Work;

extern Ent D_800D4CCC[];
extern SpriteFrame D_800D5CC8[];
extern Obj D_800F7D28[];
int func_80059E9C();
int func_800AAC88();
int func_800AABC8();
int func_800AAC08();
int func_800A0F88();
int rcos_v3();
int rsin();

void func_80064D1C(Work *arg0, u16 arg1, u8 arg2, u8 arg3) {
    GsSPRITE sp;
    s32 i, k;
    s32 a;
    Ent *e;
    Obj *o;

    e = &D_800D4CCC[arg2];
    o = &D_800F7D28[arg0->x472];
    func_80059E9C(&sp, &D_800D5CC8[e->frame], arg3);
    for (i = 0; i < 2; i++) {
        for (k = 0; k < 10; k++) {
            setPolyFT4(&arg0->p[i][k]);
            func_800AAC88(&arg0->p[i][k], 1);
            arg0->p[i][k].r0 = arg0->p[i][k].g0 = arg0->p[i][k].b0 = 0x80;
            arg0->p[i][k].u0 = arg0->p[i][k].u2 = sp.u;
            arg0->p[i][k].u1 = arg0->p[i][k].u3 = sp.u + sp.w - 1;
            arg0->p[i][k].v0 = arg0->p[i][k].v1 = sp.v;
            arg0->p[i][k].v2 = arg0->p[i][k].v3 = sp.v + sp.h - 1;
            if (arg3 == 1) {
                arg0->p[i][k].tpage = func_800AABC8((sp.attribute >> 24) & 3, 1, 0x300, 0x100);
                arg0->p[i][k].clut = func_800AAC08(sp.cx, sp.cy);
            } else {
                arg0->p[i][k].tpage = func_800AABC8((sp.attribute >> 24) & 3, 1, 0x340, 0x100);
                arg0->p[i][k].clut = func_800AAC08(sp.cx, sp.cy);
            }
        }
    }
    arg0->x46E = arg1;
    arg0->x470 = 0;
    arg0->x471 = 0;
    func_800A0F88(&arg0->m, 0, 0x20);
    for (i = 0; i < 3; i++) {
        arg0->m.m[i][i] = 0x1000;
    }
    a = (e->angle << 12) / 360 + o->unk0A;
    arg0->x37C = (o->x + e->radius * rcos_v3(a)) >> 12;
    arg0->x380 = -o->z >> 12;
    arg0->x384 = (o->y - e->radius * rsin(a)) >> 12;
}
