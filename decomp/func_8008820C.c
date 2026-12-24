/* hud_special_gauge_bar_draw - Draws one team's special-shot gauge as a shaded coloured bar that gets longer as the gauge fills. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
    u8 r3, g3, b3, pad3;
    s16 x3, y3;
} POLY_G4;
#define addPrim(ot, p) \
    ((p)->tag = ((p)->tag & 0xFF000000) | (*(ot) & 0xFFFFFF)), \
    (*(ot) = (*(ot) & 0xFF000000) | ((u32)(p) & 0xFFFFFF))
typedef struct { s32 pad0; u32 *ot; } Ctx;
extern s32 D_800FC368[];
extern u8 D_800F0FA7;
extern s32 D_800E9628;
extern POLY_G4 D_80102BE8[][2];
int fixed_mul();
#define P (&D_80102BE8[arg1][D_800E9628])

void hud_special_gauge_bar_draw(Ctx *arg0, s32 arg1) {
    s32 h;
    s32 v;
    u8 r, g, b;
    s32 x;

    h = fixed_mul(D_800FC368[arg1], 0xBD7) >> 12;
    if (h > 0) {
        v = D_800FC368[arg1] >> 12;
        r = v * 26 / 100 - 32;
        g = v * 250 / 100;
        b = (v << 6) / 100;
        if (arg1 != D_800F0FA7) {
            x = 0x93 - h;
                        P->r0 = r;
            P->g0 = g;
            P->b0 = b;
            P->r2 = r;
            P->g2 = g;
            P->b2 = b;
            P->r1 = 0xE0;
            P->g1 = 0;
            P->b1 = 0;
            P->r3 = 0xE0;
            P->g3 = 0;
            P->b3 = 0;
        } else {
            x = -0x8F;
                        P->r1 = r;
            P->g1 = g;
            P->b1 = b;
            P->r3 = r;
            P->g3 = g;
            P->b3 = b;
            P->r0 = 0xE0;
            P->g0 = 0;
            P->b0 = 0;
            P->r2 = 0xE0;
            P->g2 = 0;
            P->b2 = 0;
        }
                P->y0 = 0x5C;
        P->y1 = 0x5C;
        P->x0 = x;
        P->x1 = x + h;
        P->x2 = x;
        P->y2 = 100;
        P->x3 = x + h;
        P->y3 = 100;
        addPrim(arg0->ot + 2, P);
    }
}
