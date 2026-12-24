/* shotfx_fullscreen_flash_init - Prepares the full-screen picture flash of the team-spirit special move (kind 32: Paraguay, Germany, Tunisia) that appears bright and fades away in about a quarter of a second. */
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
    u8 pad[2];
    u16 frame;
} SprDef;

typedef struct {
    u8 pad[4];
    POLY_FT4 poly[2];
    s16 unk54;
    u8 unk56;
    u8 unk57;
    u8 unk58;
} Work;

extern SprDef D_800D47B4[];
extern SpriteFrame D_800D5CC8[];

void func_80059E9C();
void func_800AAC88();
u16 func_800AABC8();
u16 func_800AAC08();

void func_8005F33C(Work *arg0, u16 arg1, u8 arg2, u8 arg3) {
    GsSPRITE spr;
    s32 i;
    SprDef *d;

    d = (SprDef *)(arg2 * 4 + (u8 *)D_800D47B4);
    func_80059E9C(&spr, &D_800D5CC8[d->frame], arg3);
    for (i = 0; i < 2; i++) {
        ((P_TAG *)&arg0->poly[i])->len = (u8)9, ((P_TAG *)&arg0->poly[i])->code = (u8)0x2C;
        func_800AAC88(&arg0->poly[i], 1);
        arg0->poly[i].r0 = arg0->poly[i].g0 = arg0->poly[i].b0 = 0x80;
        arg0->poly[i].u0 = arg0->poly[i].u1 = spr.u;
        arg0->poly[i].u2 = arg0->poly[i].u3 = spr.u + spr.w - 1;
        arg0->poly[i].v0 = arg0->poly[i].v2 = spr.v;
        arg0->poly[i].v1 = arg0->poly[i].v3 = spr.v + spr.h - 1;
        if (arg3 == 1) {
            arg0->poly[i].tpage = func_800AABC8((spr.attribute >> 24) & 3, 1, 0x300, 0x100);
            arg0->poly[i].clut = func_800AAC08(spr.cx, spr.cy);
        } else {
            arg0->poly[i].tpage = func_800AABC8((spr.attribute >> 24) & 3, 1, 0x340, 0x100);
            arg0->poly[i].clut = func_800AAC08(spr.cx, spr.cy);
        }
    }
    arg0->unk54 = arg1;
    arg0->unk57 = 1;
    arg0->unk56 = 0;
    arg0->unk58 = 0xFF;
}
