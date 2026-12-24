/* fx33_debris_init - Prepares the 20 small triangular bits of one burst of the common effect that follows most special shots: gives each its picture for both screen buffers and sets the start frame. */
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
} POLY_FT3;

typedef struct {
    u8 pad[6];
    u16 frame;
    u8 pad8[14];
} SprDef;

typedef struct {
    POLY_FT3 poly[2];
    u8 pad40[0x68 - 0x40];
} Elem;

typedef struct {
    s16 a;
    u8 pad[6];
} Ent8;

typedef struct {
    u8 pad[0x20];
    Ent8 ent[4];
    Elem e[20];
    s16 unk860;
    u8 pad862;
    u8 unk863;
} Work;

extern SprDef D_800D53D0[];
extern SpriteFrame D_800D5CC8[];

void func_80059E9C();
void func_800AACB8();
void func_800AAC88();
void func_800A0F88();
u16 func_800AABC8();
u16 func_800AAC08();

void func_8006FF18(Work *arg0, u16 arg1, u8 arg2, u8 arg3) {
    GsSPRITE spr;
    s32 i;
    s32 j;
    SprDef *d;
    Elem *e;
    POLY_FT3 *p;

    d = (SprDef *)(arg2 * 22 + (u8 *)D_800D53D0);
    func_80059E9C(&spr, &D_800D5CC8[d->frame], arg3);
    arg0->unk860 = arg1;
    arg0->unk863 = 0;
    e = arg0->e;
    for (i = 0; i < 20; i++, e++) {
        for (j = 0; j < 2; j++) {
            p = &e->poly[j];
            func_800AACB8(p);
            func_800AAC88(p, 1);
            p->r0 = p->g0 = p->b0 = 0xFF;
            p->u0 = p->u1 = spr.u;
            p->u2 = spr.u + spr.w - 1;
            p->v0 = p->v2 = spr.v;
            p->v1 = spr.v + spr.h - 1;
            if (arg3 == 1) {
                p->tpage = func_800AABC8((spr.attribute >> 24) & 3, 1, 0x300, 0x100);
                p->clut = func_800AAC08(spr.cx, spr.cy);
            } else {
                p->tpage = func_800AABC8((spr.attribute >> 24) & 3, 1, 0x340, 0x100);
                p->clut = func_800AAC08(spr.cx, spr.cy);
            }
        }
    }
    e = (Elem *)arg0->ent;
    func_800A0F88(e, 0, 0x20);
    for (i = 0; i < 3; i++) {
        arg0->ent[i].a = 0x1000;
    }
}
