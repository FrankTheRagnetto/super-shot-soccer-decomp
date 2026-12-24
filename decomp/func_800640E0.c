/* fx26_scrolling_tiles_init - Prepares the big scrolling tiled picture (a 3x3 grid of picture squares, kept twice for the two screen buffers) that sweeps across the screen during the effect of special move kind 26, by choosing its picture from the effect table and setting its start frame. (name and description are a best reading, not yet confirmed) */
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
    u8 pad[0xC];
    u16 frame;
    u8 padE[2];
} SprDef;

typedef struct {
    u8 pad[4];
    POLY_FT4 poly[2][3][3];
    s32 unk2D4;
    s32 unk2D8;
    s16 unk2DC;
} Work;

extern SprDef D_800D4BC4[];
extern SpriteFrame D_800D5CC8[];

void func_80059E9C();
void func_800AACD8();
void func_800AAC88();
u16 func_800AABC8();
u16 func_800AAC08();

void func_800640E0(Work *arg0, u16 arg1, u8 arg2, u8 arg3) {
    GsSPRITE spr;
    s32 i;
    s32 j;
    s32 k;
    SprDef *d;

    d = (SprDef *)(arg2 * 16 + (u8 *)D_800D4BC4);
    func_80059E9C(&spr, &D_800D5CC8[d->frame], arg3);
    arg0->unk2DC = arg1;
    arg0->unk2D4 = 0xC0000;
    arg0->unk2D8 = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            for (k = 0; k < 3; k++) {
                func_800AACD8(&arg0->poly[i][j][k]);
                func_800AAC88(&arg0->poly[i][j][k], 1);
                arg0->poly[i][j][k].r0 = arg0->poly[i][j][k].g0 = arg0->poly[i][j][k].b0 = 0x80;
                arg0->poly[i][j][k].u0 = arg0->poly[i][j][k].u1 = spr.u;
                arg0->poly[i][j][k].u2 = arg0->poly[i][j][k].u3 = spr.u + spr.w - 1;
                arg0->poly[i][j][k].v0 = arg0->poly[i][j][k].v2 = spr.v;
                arg0->poly[i][j][k].v1 = arg0->poly[i][j][k].v3 = spr.v + spr.h - 1;
                if (arg3 == 1) {
                    arg0->poly[i][j][k].tpage = func_800AABC8((spr.attribute >> 24) & 3, 1, 0x300, 0x100);
                    arg0->poly[i][j][k].clut = func_800AAC08(spr.cx, spr.cy);
                } else {
                    arg0->poly[i][j][k].tpage = func_800AABC8((spr.attribute >> 24) & 3, 1, 0x340, 0x100);
                    arg0->poly[i][j][k].clut = func_800AAC08(spr.cx, spr.cy);
                }
            }
        }
    }
}
