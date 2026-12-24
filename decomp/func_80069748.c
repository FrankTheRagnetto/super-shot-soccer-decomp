/* fx_ground_disc_init - Prepares a flat picture lying on the grass, made of four quarter tiles, centred on the player or on the ball, for special-shot effect kinds 15 and 18. */
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} POLY_FT4;
typedef struct {
    u8 attr[4];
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
typedef struct {
    u32 attribute;
    u16 w, h, clut_x, clut_y, mx, my;
    u8 u, v;
    u8 pad12[2];
} SpriteFrame;
typedef struct {
    u8 pad[0x6];
    u16 frame;
    u8 pad8[2];
    u8 flag;
    u8 padB;
} Entry;
typedef struct {
    u8 pad[0x18];
    s32 x;
    s32 y;
    u8 pad20[0x100 - 0x20];
} Obj;
typedef struct {
    u32 addr : 24;
    u32 len : 8;
    u8 r0, g0, b0, code;
} P_TAG;
#define setlen(p, _len) (((P_TAG *)(p))->len = (u8)(_len))
#define setcode(p, _code) (((P_TAG *)(p))->code = (u8)(_code))
#define setPolyFT4(p) setlen(p, 9), setcode(p, 0x2C)
typedef struct {
    u8 pad[0x10];
    MATRIX m;
    POLY_FT4 poly[2][4];
    u8 pad170[4];
    s16 f174;
    s16 f176;
    s16 f178;
    u16 f17A;
    u8 pad17C[2];
    u8 f17E;
} Thing;

extern Entry D_800D50B0[];
extern SpriteFrame D_800D5CC8[];
extern Obj D_800F7D28[];
extern Obj D_800F9428;
int func_80059E9C();
void func_800AAC88();
int func_800AABC8();
int func_800AAC08();

void func_80069748(Thing *obj, u16 arg1, u8 arg2, u8 arg3) {
    GsSPRITE spr;
    Obj *src;
    Entry *e;
    s32 i;
    s32 j;

    e = &D_800D50B0[arg2];
    if (e->flag != 0) {
        src = &D_800F7D28[obj->f17E];
    } else {
        src = &D_800F9428;
    }
    func_80059E9C(&spr, &D_800D5CC8[e->frame], arg3);
    obj->f17A = arg1;
    obj->f174 = src->x >> 12;
    obj->f176 = 0;
    obj->f178 = src->y >> 12;
    for (i = 0; i < 3; i++) {
        obj->m.m[i][i] = 0x1000;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            setPolyFT4(&obj->poly[i][j]);
            func_800AAC88(&obj->poly[i][j], 1);
            obj->poly[i][j].u0 = obj->poly[i][j].u1 = spr.u;
            obj->poly[i][j].u2 = obj->poly[i][j].u3 = spr.u + spr.w - 1;
            obj->poly[i][j].v0 = obj->poly[i][j].v2 = spr.v;
            obj->poly[i][j].v1 = obj->poly[i][j].v3 = spr.v + spr.h - 1;
            if (arg3 == 1) {
                obj->poly[i][j].tpage = func_800AABC8(spr.attr[3] & 3, 1, 0x300, 0x100);
                obj->poly[i][j].clut = func_800AAC08(spr.cx, spr.cy);
            } else {
                obj->poly[i][j].tpage = func_800AABC8(spr.attr[3] & 3, 1, 0x340, 0x100);
                obj->poly[i][j].clut = func_800AAC08(spr.cx, spr.cy);
            }
        }
        obj->poly[i][0].u1 = obj->poly[i][0].u3 = spr.u;
        obj->poly[i][0].u0 = obj->poly[i][0].u2 = spr.u + (spr.w >> 1) - 1;
        obj->poly[i][0].v0 = obj->poly[i][0].v1 = spr.v;
        obj->poly[i][0].v2 = obj->poly[i][0].v3 = spr.v + (spr.h >> 1) - 1;
        obj->poly[i][1].u2 = obj->poly[i][1].u3 = spr.u + (spr.w >> 1);
        obj->poly[i][1].u0 = obj->poly[i][1].u1 = spr.u + spr.w - 1;
        obj->poly[i][1].v1 = obj->poly[i][1].v3 = spr.v;
        obj->poly[i][1].v0 = obj->poly[i][1].v2 = spr.v + (spr.h >> 1) - 1;
        obj->poly[i][2].u0 = obj->poly[i][2].u2 = spr.u + (spr.w >> 1);
        obj->poly[i][2].u1 = obj->poly[i][2].u3 = spr.u + spr.w - 1;
        obj->poly[i][2].v0 = obj->poly[i][2].v1 = spr.v + spr.h - 1;
        obj->poly[i][2].v2 = obj->poly[i][2].v3 = spr.v + (spr.h >> 1);
        obj->poly[i][3].u0 = obj->poly[i][3].u1 = spr.u;
        obj->poly[i][3].u2 = obj->poly[i][3].u3 = spr.u + (spr.w >> 1) - 1;
        obj->poly[i][3].v0 = obj->poly[i][3].v2 = spr.v + (spr.h >> 1);
        obj->poly[i][3].v1 = obj->poly[i][3].v3 = spr.v + spr.h - 1;
    }
}
