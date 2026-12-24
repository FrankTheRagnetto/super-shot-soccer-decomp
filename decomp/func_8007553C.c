/* text_draw_glyphs - Draws a line of coded text letter by letter in the chosen colour, aligned left, centred or right, using one of the game's three fonts. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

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

typedef struct {
    u16 adv;
    u16 tpage;
    u8 u;
    u8 v;
} Glyph;

extern GsSPRITE D_800DF604;
extern Glyph D_800DF628[];
extern Glyph D_800DFD28[];
extern Glyph D_800DF9A8[];

void GsSortFastSprite();

#define SPR ((GsSPRITE *)0x1F800000)
#define SPR_X (*(s16 *)0x1F800004)
#define SPR_Y (*(s16 *)0x1F800006)
#define SPR_W (*(u16 *)0x1F800008)
#define SPR_H (*(u16 *)0x1F80000A)
#define SPR_TPAGE (*(u16 *)0x1F80000C)
#define SPR_U (*(u8 *)0x1F80000E)
#define SPR_V (*(u8 *)0x1F80000F)
#define SPR_R (*(u8 *)0x1F800014)
#define SPR_G (*(u8 *)0x1F800015)
#define SPR_B (*(u8 *)0x1F800016)

void text_draw_glyphs(void *ot, u16 pri, s16 x, s16 y, u8 align, s32 width, s32 n, u16 *str, u8 r, u8 g, u8 b) {
    s32 c;
    s32 i;

    switch (align) {
    case 1:
        x = x - width / 2;
        break;
    case 2:
        x = x - width;
        break;
    }
    *SPR = D_800DF604;
    SPR_R = r;
    SPR_G = g;
    SPR_B = b;
    SPR_Y = y;
    if (*str < 0x1000) {
        SPR_H = 0x10;
        SPR_W = 8;
        for (i = 0; i < n; i++) {
            c = *str++;
            if (c > 0) {
                SPR_X = x;
                SPR_TPAGE = D_800DF628[c].tpage;
                SPR_U = D_800DF628[c].u;
                SPR_V = D_800DF628[c].v;
                GsSortFastSprite(SPR, ot, pri);
            }
            x += D_800DF628[c].adv;
        }
    } else if (*str < 0x2000) {
        SPR_H = 0x10;
        SPR_W = 0x10;
        for (i = 0; i < n; i++) {
            c = *str++ & 0xFFF;
            if (c > 0) {
                SPR_X = x;
                SPR_TPAGE = D_800DFD28[c].tpage;
                SPR_U = D_800DFD28[c].u;
                SPR_V = D_800DFD28[c].v;
                GsSortFastSprite(SPR, ot, pri);
            }
            x += D_800DFD28[c].adv;
        }
    } else {
        SPR_H = 8;
        SPR_W = 8;
        for (i = 0; i < n; i++) {
            c = *str++ & 0xFFF;
            if (c > 0) {
                SPR_X = x;
                SPR_TPAGE = D_800DF9A8[c].tpage;
                SPR_U = D_800DF9A8[c].u;
                SPR_V = D_800DF9A8[c].v;
                GsSortFastSprite(SPR, ot, pri);
            }
            x += D_800DF9A8[c].adv;
        }
    }
}
