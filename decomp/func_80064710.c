/* fx32_picture_zoom_draw - Draws, each frame, a flat picture of special move kind 32 that appears in the middle of the screen changing size, holds, then moves to its final place on the screen, and says when it is finished. */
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
typedef struct { s16 vx, vy; } DVECTOR;
typedef struct {
    u16 a;       /* 0x00 */
    u16 b;       /* 0x02 */
    u16 c;       /* 0x04 */
    u16 d;       /* 0x06 */
    u16 e;       /* 0x08 */
    u16 padA;
    s32 s0;      /* 0x0C */
    s32 s1;      /* 0x10 */
    s32 s2;      /* 0x14 */
    s16 px;      /* 0x18 */
    s16 py;      /* 0x1A */
    s16 off;     /* 0x1C */
    u16 frame;   /* 0x1E */
} Anim2;
typedef struct {
    GsSPRITE *spr;
    u16 t;
    u8 side;
} Ctl;
extern Anim2 D_800D4BF4[];
extern SpriteFrame D_800D5CC8[];
extern s32 D_800E9628;
extern GsOT D_800ECE48[];
u8 player_attack_dir(short);
void fx_timer_tick(u16 *, u8);
void fx_sprite_from_def(GsSPRITE *, SpriteFrame *, s32);
int GsSortSprite_v3();

s32 fx32_picture_zoom_draw(Ctl *c, u8 id, u8 arg2) {
    Anim2 *e;
    s32 pad[10];
    DVECTOR pos;
    s16 off;
    s32 sc;
    u16 t;
    u16 n;
    s32 side;

    e = &D_800D4BF4[id];
    fx_sprite_from_def(c->spr, &D_800D5CC8[e->frame], arg2);
    c->spr->r = c->spr->g = c->spr->b = 0xFF;
    side = player_attack_dir(c->side);
    off = 0;
    if (side) {
        off = e->off;
    }
    pos.vx = 0;
    pos.vy = 0;
    t = c->t;
    if (t >= e->a + e->b + e->c + e->d + e->e) {
        return 1;
    }
    if (t >= e->a + e->b + e->c + e->d) {
        sc = e->s2;
        pos.vx = off + e->px;
        pos.vy = e->py;
        c->spr->attribute = 0;
    } else if (t >= e->a + e->b + e->c) {
        if (e->d != 0) {
            s32 m = t - e->a - e->b - e->c;
            sc = (e->s2 - e->s1) * m / e->d + e->s1;
            pos.vx = (e->px + off) * m / e->d;
            pos.vy = e->py * (c->t - e->a - e->b - e->c) / e->d;
        } else {
            pos.vx = e->px;
            sc = e->s2;
            pos.vy = e->py;
        }
        c->spr->attribute = 0;
    } else if (t >= e->a + e->b) {
        sc = e->s1;
        c->spr->attribute = 0;
    } else if (t >= e->a) {
        n = t - e->a;
        if (e->b != 0) {
            sc = (e->s1 - e->s0) * (t - e->a) / e->b + e->s0;
        } else {
            sc = e->s1;
        }
        c->spr->r = c->spr->g = c->spr->b = n * 255 / e->b;
    } else {
        goto end;
    }
    c->spr->rotate = 0;
    c->spr->scalex = c->spr->scaley = sc;
    c->spr->x = pos.vx;
    c->spr->y = pos.vy;
    GsSortSprite_v3(c->spr, &D_800ECE48[D_800E9628], 1);
end:
    fx_timer_tick(&c->t, arg2);
    return 0;
}
