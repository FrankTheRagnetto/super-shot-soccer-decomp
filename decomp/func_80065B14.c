/* shotfx_ring_aura_init - Prepares the three glowing five-sided rings used by special moves 13, 22 and 31: builds their triangle pieces in the team's effect picture, all dark, with only the first ring switched on. */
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
    u8 pad[0xA];
    u16 frame;
    u8 padC[0x10];
} SprDef;

typedef struct {
    POLY_FT3 poly[2][5];
    u8 pad140[0x1C6 - 0x140];
    u8 flag;
    u8 pad1C7;
} Elem;
typedef struct { s16 a; u8 pad[6]; } Ent8;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { u8 pad[0x20]; Elem e[3]; MATRIX m; s16 unk598; u8 unk59A; } Work;
extern SprDef D_800D4D4C[];
extern SpriteFrame D_800D5CC8[];

void func_80059E9C();
void func_800AAC88();
void func_800A0F88();
u16 func_800AABC8();
u16 func_800AAC08();

void func_80065B14(Work *arg0, u16 arg1, u8 arg2, u8 arg3) {
    GsSPRITE spr;
    s32 i;
    s32 j;
    s32 k;
    SprDef *d = (SprDef *)(arg2 * 28 + (u8 *)D_800D4D4C);
    Elem *e;

    func_80059E9C(&spr, &D_800D5CC8[d->frame], arg3);
    for (i = 0, e = arg0->e; i < 3; i++, e++) {
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 5; k++) {
                ((P_TAG *)(&e->poly[j][k]))->len = (u8)7, ((P_TAG *)(&e->poly[j][k]))->code = (u8)0x24;
                func_800AAC88((&e->poly[j][k]), 1);
                e->poly[j][k].r0 = e->poly[j][k].g0 = e->poly[j][k].b0 = 0;
                e->poly[j][k].u0 = spr.u;
                e->poly[j][k].u2 = e->poly[j][k].u1 = spr.u + spr.w - 1;
                e->poly[j][k].v0 = e->poly[j][k].v1 = spr.v;
                e->poly[j][k].v2 = spr.v + spr.h - 1;
                if (arg3 == 1) {
                    e->poly[j][k].tpage = func_800AABC8((spr.attribute >> 24) & 3, 1, 0x300, 0x100);
                    e->poly[j][k].clut = func_800AAC08(spr.cx, spr.cy);
                } else {
                    e->poly[j][k].tpage = func_800AABC8((spr.attribute >> 24) & 3, 1, 0x340, 0x100);
                    e->poly[j][k].clut = func_800AAC08(spr.cx, spr.cy);
                }
            }
        }
    }
    arg0->unk598 = arg1;
    arg0->unk59A = 0;
    arg0->e[0].flag = 1;
    arg0->e[1].flag = 0;
    arg0->e[2].flag = 0;
    func_800A0F88(&arg0->m, 0, 0x20);
    for (j = 0; j < 3; j++) {
        arg0->m.m[j][j] = 0x1000;
    }
}
