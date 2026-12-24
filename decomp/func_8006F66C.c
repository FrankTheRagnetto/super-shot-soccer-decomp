/* fx08_quad_burst_init - Prepares the four white 3D picture squares (kept twice for the two screen buffers) of special-shot effect kind 8, with the picture flipped, and sets their start frame. (name and description are a best reading, not yet confirmed) */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;

typedef struct {
    u32 addr : 24;
    u32 len : 8;
    u8 r0, g0, b0, code;
} P_TAG;

typedef struct {
    u32 addr : 24;
    u32 len : 8;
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

typedef struct SpriteFrame {
    u32 attribute;
    u16 w;
    u16 h;
    u16 clut_x;
    u16 clut_y;
    u16 mx;
    u16 my;
    u8  u;
    u8  v;
    u8  pad12[2];
} SpriteFrame;

typedef struct {
    u8 pad[6];
    u16 frame;
    u8 pad8[4];
} SprDef12;

typedef struct {
    u8 pad[0x10];
    POLY_FT4 poly[2][4];
    u8 pad150[0x168 - 0x150];
    s16 unk168;
} Work;

extern SprDef12 D_800D5394[];
extern SpriteFrame D_800D5CC8[];

void func_80059E9C();
u16 func_800AABC8();
u16 func_800AAC08();

void func_8006F66C(Work *arg0, s16 arg1, u8 arg2, u8 arg3) {
    GsSPRITE spr;
    s32 i;
    s32 j;
    SprDef12 *d;

    arg0->unk168 = arg1;
    d = (SprDef12 *)(arg2 * 12 + (u8 *)D_800D5394);
    func_80059E9C(&spr, &D_800D5CC8[d->frame], arg3);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            ((P_TAG *)&arg0->poly[i][j])->len = (u8)9, ((P_TAG *)&arg0->poly[i][j])->code = (u8)0x2C;
            arg0->poly[i][j].r0 = arg0->poly[i][j].g0 = arg0->poly[i][j].b0 = 0xFF;
            arg0->poly[i][j].u0 = arg0->poly[i][j].u1 = spr.u + spr.w - 1;
            arg0->poly[i][j].u2 = arg0->poly[i][j].u3 = spr.u;
            arg0->poly[i][j].v0 = arg0->poly[i][j].v2 = spr.v + spr.h - 1;
            arg0->poly[i][j].v1 = arg0->poly[i][j].v3 = spr.v;
            if (arg3 == 1) {
                arg0->poly[i][j].tpage = func_800AABC8((spr.attribute >> 24) & 3, 1, 0x300, 0x100);
                arg0->poly[i][j].clut = func_800AAC08(spr.cx, spr.cy);
            } else {
                arg0->poly[i][j].tpage = func_800AABC8((spr.attribute >> 24) & 3, 1, 0x340, 0x100);
                arg0->poly[i][j].clut = func_800AAC08(spr.cx, spr.cy);
            }
        }
    }
}
