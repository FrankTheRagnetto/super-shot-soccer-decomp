/* sprite_draw_image - Draws a 2D screen object as a picture, plain or scaled and rotated. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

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
    u16 unk0;
    u16 pri;
    u32 attribute;
    s32 x;
    s32 y;
    u8 pad10[0x28];
    s32 w;
    s32 h;
    u8 pad40[0x10];
    u16 tpage;
    u8 u;
    u8 v;
    u16 cx;
    u16 cy;
    s32 r;
    s32 g;
    s32 b;
    u8 pad64[0x3C];
    s16 mx;
    s16 my;
    s16 scalex;
    s16 pad_a6;
    s16 scaley;
    u8 padAA[0x12];
    u16 rotate;
} Spr;

#define SPR ((GsSPRITE *)0x1F800000)

extern u16 D_801165B2;
void GsSortSprite_v3();
void GsSortFastSprite();

void sprite_draw_image(Spr *s, u8 mode, void *ot)
{
    u16 pri;
    s32 rot;

    SPR->attribute = s->attribute;
    SPR->x = s->x >> 12;
    SPR->y = s->y >> 12;
    SPR->w = s->w >> 12;
    SPR->h = s->h >> 12;
    SPR->tpage = s->tpage;
    SPR->u = s->u;
    SPR->v = s->v;
    SPR->cx = s->cx;
    SPR->cy = s->cy;
    SPR->r = s->r >> 12;
    SPR->g = s->g >> 12;
    SPR->b = s->b >> 12;
    pri = s->pri;
    if (mode != 0) {
        SPR->mx = s->mx;
        SPR->my = s->my;
        SPR->scalex = s->scalex;
        SPR->scaley = s->scaley;
        rot = (s->rotate & 0xFFF) * 360;
        if (rot == 0) {
            rot = 1;
        }
        SPR->rotate = rot;
        GsSortSprite_v3(SPR, ot, (u16)(pri << D_801165B2));
    } else {
        GsSortFastSprite(SPR, ot, (u16)(pri << D_801165B2));
    }
}
