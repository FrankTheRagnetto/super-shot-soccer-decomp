/* shotfx_ball_ribbon_init - Prepares the coloured ribbon that streams behind the ball during some special shots (kinds 0, 7, 18, 19): builds its strip of picture pieces, one slice of the picture each, in the team's colours. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct SpriteFrame {
    u32 attribute; u16 w; u16 h; u16 clut_x; u16 clut_y; u16 mx; u16 my; u8 u; u8 v; u8 pad12[2];
} SpriteFrame;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage;
    s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } POLY_FT4;
typedef struct { u8 pad[4]; u16 frame; u8 count; u8 r, g, b; u8 pad0A[2]; } Ent;
typedef struct {
    u8 pad[0x224];
    POLY_FT4 p[2][29];
    u16 xB34;
    u8 xB36; u8 xB37; u8 xB38;
} W;
extern Ent D_800D41FC[];
extern SpriteFrame D_800D5CC8[];
void func_800AAC88();
u16 func_800AABC8();
u16 func_800AAC08();
typedef struct { unsigned addr : 24; unsigned len : 8; u8 r0, g0, b0, code; } P_TAG;
#define setlen(p, _len) (((P_TAG *)(p))->len = (u8)(_len))
#define setcode(p, _code) (((P_TAG *)(p))->code = (u8)(_code))
#define setPolyFT4(p) setlen(p, 9), setcode(p, 0x2C)

void func_8005D090(W *w, u16 arg1, u8 arg2, u8 mode) {
    Ent *e;
    SpriteFrame *f;
    s32 i;
    s32 n;

    e = &D_800D41FC[arg2];
    f = &D_800D5CC8[e->frame];
    for (i = 0; i < 2; i++) {
        for (n = 0; n < e->count - 1; n++) {
            setPolyFT4(&w->p[i][n]);
            func_800AAC88(&w->p[i][n], 1);
            w->p[i][n].r0 = e->r;
            w->p[i][n].g0 = e->g;
            w->p[i][n].b0 = e->b;
            w->p[i][n].u0 = w->p[i][n].u1 = w->p[i][n].u2 = w->p[i][n].u3 = f->u;
            w->p[i][n].v0 = w->p[i][n].v1 = w->p[i][n].v2 = w->p[i][n].v3 = f->v + (n * 16) / e->count;
            if (mode == 1) {
                w->p[i][n].tpage = func_800AABC8((f->attribute >> 24) & 3, 1, 0x300, 0x100);
            } else {
                w->p[i][n].tpage = func_800AABC8((f->attribute >> 24) & 3, 1, 0x340, 0x100);
            }
            if (mode == 1) {
                w->p[i][n].clut = func_800AAC08(f->clut_x + 0x3C0, f->clut_y + 0x1C0);
            } else {
                w->p[i][n].clut = func_800AAC08(f->clut_x + 0x3E0, f->clut_y + 0x1C0);
            }
        }
    }
    w->xB37 = 0;
    w->xB36 = 0;
    w->xB34 = arg1;
    w->xB38 = 0;
}
