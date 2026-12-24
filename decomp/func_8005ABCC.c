/* shotfx_ball_flash_draw - Draws, each frame, the spinning flash of a special-shot effect on the ball (or on a fixed screen spot), fading in and out, and says when it is finished. */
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

typedef struct { u32 a[5]; } T14;

typedef struct {
    u16 in;
    u16 hold;
    u16 out;
    u16 wait;
    u16 a8;
    u16 aA;
    u16 fin;
    u16 fhold;
    u16 fout;
    u16 spr1;
    u16 spr2;
    u8 step;
    u8 base;
    u8 fixed;
    u8 pad19;
} Fx;

typedef struct {
    u16 x;
    u16 y;
    u16 z;
} Pos;

typedef struct {
    GsSPRITE *spr;
    u8 pad4[0x2A - 4];
    u16 t;
    u8 bright;
} Ctx;

extern Fx D_800D3D78[];
extern T14 D_800D5CC8[];
extern T14 D_800ECE48[];
extern s32 D_800E9628;
extern u16 D_800FC404;
void *object_screen_pos_get(u8);
void fx_timer_tick(u16 *, u8);
s32 special_fx_is_frozen(u8);
void fx_sprite_from_def();
void GsSortSprite_v3(GsSPRITE *, T14 *, u16);

s32 shotfx_ball_flash_draw(Ctx *arg0, u8 arg1, u8 arg2) {
    Pos pos;
    Fx *e;
    u16 s0;
    u16 s6;
    s32 k;
    u16 *src;
    u16 *dst;
    s32 v;
    s32 d;
    s32 q;

    e = &D_800D3D78[arg1];
    if (arg0->t >= e->wait + e->out + e->hold + e->in) {
        return 1;
    }
    if (arg0->t >= e->out + e->hold + e->in) {
        d = arg0->t - (e->out + e->hold + e->in);
        s0 = d;
        s6 = e->hold - d;
    } else if (arg0->t < e->hold + e->in) {
        if (arg0->t < e->in) {
            fx_timer_tick(&arg0->t, arg2);
            return 0;
        }
        s0 = s6 = arg0->t - e->in;
    }
    if (special_fx_is_frozen(arg2) == 0) {
            if (arg0->t < e->fout + e->fhold + e->fin + e->in) {
            if (arg0->t >= e->fhold + e->fin + e->in) {
                if (s0 < e->fin) {
                    arg0->bright = e->step * (e->fin - s0);
                } else {
                    arg0->bright = 0;
                }
            } else if (arg0->t >= e->fin + e->in) {
                v = e->step * e->fin;
                if (e->base < v) {
                    arg0->bright = v;
                } else {
                    arg0->bright = e->base;
                }
            } else if (arg0->t >= e->in) {
                v = e->step * s0;
                if (e->base < v) {
                    arg0->bright = v;
                } else {
                    arg0->bright = e->base;
                }
            }
        }
    }
    fx_timer_tick(&arg0->t, arg2);
    if (e->fixed) {
        src = &D_800FC404;
        for (k = 0; k < 3; k++) {
            ((u16 *)&pos)[k] = src[k];
        }
    } else {
        src = object_screen_pos_get(0x17);
        for (k = 0; k < 3; k++) {
            ((u16 *)&pos)[k] = src[k];
        }
    }
    if (((s16)pos.z >> 5) - 1 > 0) {
        fx_sprite_from_def(arg0->spr, &D_800D5CC8[e->spr1], arg2);
        arg0->spr->x = pos.x;
        arg0->spr->y = pos.y;
        arg0->spr->scalex = (e->aA << 11) / ((s16)pos.z >> 5) + s6 * e->a8;
        arg0->spr->r = arg0->spr->g = arg0->spr->b = arg0->bright;
        arg0->spr->scaley = arg0->spr->scalex;
        arg0->spr->rotate = arg0->t * 0x16800;
        GsSortSprite_v3(arg0->spr, &D_800ECE48[D_800E9628], ((s16)pos.z >> 5) - 1);
        GsSortSprite_v3(arg0->spr, &D_800ECE48[D_800E9628], ((s16)pos.z >> 5) - 1);
        fx_sprite_from_def(arg0->spr, &D_800D5CC8[e->spr2], arg2);
        arg0->spr->x = pos.x;
        arg0->spr->y = pos.y;
        q = e->aA;
        arg0->spr->scalex = ((q / 3) << 12) / ((s16)pos.z >> 5) + s6 * e->a8;
        arg0->spr->rotate = arg0->t * 0x16800;
        arg0->spr->r = arg0->spr->g = arg0->spr->b = arg0->bright;
        arg0->spr->scaley = arg0->spr->scalex;
        GsSortSprite_v3(arg0->spr, &D_800ECE48[D_800E9628], ((s16)pos.z >> 5) - 1);
    }
    return 0;
}
