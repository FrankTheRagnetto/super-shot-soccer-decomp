/* fx32_picture_spin_draw - Draws, each frame, two copies of a flat picture turning in the middle of the screen during special move kind 32, brightening and changing size until they line up, then fading out, and says when it is finished. */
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
typedef struct { u32 length; void *org; u32 offset; u32 point; void *tag; } GsOT;
typedef struct SpriteFrame {
    u32 attribute; u16 w; u16 h; u16 clut_x; u16 clut_y; u16 mx; u16 my; u8 u; u8 v; u8 pad12[2];
} SpriteFrame;
typedef struct {
    u16 start;   /* 0x00 */
    u16 len1;    /* 0x02 */
    u16 len2;    /* 0x04 */
    s16 rot;     /* 0x06 */
    s16 k8;      /* 0x08 */
    u16 padA;
    s32 sc0;     /* 0x0C */
    s32 sc1;     /* 0x10 */
    u16 sy;      /* 0x14 */
    u16 pad16;
    u16 frame;   /* 0x18 */
    u8 bright;   /* 0x1A */
    u8 pad1B;
} Anim;
typedef struct {
    GsSPRITE *spr;
    u16 t;
} Ctl;
extern Anim D_800D4C54[];
extern SpriteFrame D_800D5CC8[];
extern s32 D_800E9628;
extern GsOT D_800ECE48[];
void fx_timer_tick(u16 *, u8);
void fx_sprite_from_def(GsSPRITE *, SpriteFrame *, s32);
void GsSortSprite_v3();

s32 fx32_picture_spin_draw(Ctl *c, u8 id, u8 arg2) {
    Anim *e;
    u16 start;
    u16 len1;
    u16 t;
    u16 n;
    s32 d;
    s32 rot1;
    s32 rot2;
    s16 scale;
    u8 br;
    s32 pad[10];

    e = &D_800D4C54[id];
    fx_sprite_from_def(c->spr, &D_800D5CC8[e->frame], arg2);
    br = 0xFF;
    start = e->start;
    len1 = e->len1;
    t = c->t;
    scale = 0x1000;
    if (t >= start + len1 + e->len2) {
        return 1;
    }
    if (t >= start + len1) {
        d = t - start;
        c->spr->rotate = e->rot * (d << 12);
        rot2 = e->rot * ((c->t - e->start) << 12);
        n = d - len1;
        scale = e->sc1;
        rot1 = rot2;
        if (e->len2 != 0) {
            br = e->bright - e->bright * n / e->len2;
        }
    } else if (t >= start) {
        n = t - start;
        rot1 = e->rot * (n << 12);
        if (len1 != 0) {
            rot2 = e->k8 / len1;
            rot2 = rot1 + ((e->k8 * n / len1 - e->k8) << 12);
            br = e->bright * n / len1;
            scale = e->sc0 + (e->sc1 - e->sc0) * n / len1;
        } else {
            rot2 = rot1;
        }
    } else {
        goto end;
    }
    c->spr->scalex = scale;
    c->spr->scaley = e->sy;
    c->spr->r = c->spr->g = c->spr->b = br;
    c->spr->mx = c->spr->w >> 1;
    c->spr->my = c->spr->h >> 1;
    c->spr->x = 0;
    c->spr->y = 0;
    c->spr->rotate = rot1;
    GsSortSprite_v3(c->spr, &D_800ECE48[D_800E9628], 1);
    c->spr->rotate = rot2;
    GsSortSprite_v3(c->spr, &D_800ECE48[D_800E9628], 1);
end:
    fx_timer_tick(&c->t, arg2);
    return 0;
}
