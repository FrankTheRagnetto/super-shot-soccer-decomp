/* shotfx_gather_sprites_draw - Draws, each frame, the 16 small pictures that rush in towards the ball from all round it, fading in and shrinking on the way, and says when they are all gone. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u32 length; u32 org; u32 offset; u32 point; u32 tag; } GsOT;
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
typedef struct { u32 a[5]; } SpriteFrame;
typedef struct { u16 x, y, z; } Pos;
typedef struct {
    u16 start;
    u16 len;
    s32 vel;
    s32 acc;
    u16 h;
    u16 t0;
    u16 t1;
    u16 t2;
    u16 t3;
    u8 max;
    u8 step;
    u8 pad18[2];
    u16 spr1;
    u16 spr2;
    u16 pad1E;
} Anim;
typedef struct {
    GsSPRITE *spr;
    s32 pad4[32];
    s32 pos[16];
    s32 vel[16];
    s16 ang[16];
    u16 time;
    u8 cnt[16];
    u8 on[16];
    u8 pad146[16];
    u8 fade[16];
} Fx;
typedef struct { s16 a, b; } Dist;

extern Anim D_800D3F9C[];
extern SpriteFrame D_800D5CC8[];
extern Dist D_800D41BC[];
extern u8 D_800D41AC[];
extern s32 D_800E9628;
extern GsOT D_800ECE48[];

Pos *object_screen_pos_get(u8);
void fx_sprite_from_def();
void fx_timer_tick(u16 *, u8);
s32 special_fx_is_frozen(u8);
u16 rand16(void);
s32 rcos_v3();
s32 rsin();
void GsSortSprite_v3(GsSPRITE *, GsOT *, u16);

s32 shotfx_gather_sprites_draw(Fx *arg0, u8 arg1, u8 arg2) {
    Anim *e;
    Pos *p;
    s32 i;
    s32 h;
    s32 ang;
    s32 scale;
    s32 ret;

    e = &D_800D3F9C[arg1];
    p = object_screen_pos_get(0x17);
    fx_sprite_from_def(arg0->spr, &D_800D5CC8[e->spr1], arg2);
    if (arg0->time < e->start + e->len) {
        if (arg0->time >= e->start) {
            for (i = 0; i < 16; i++) {
                if (arg0->on[i] == 0) {
                    arg0->pos[i] = e->h << 12;
                    arg0->ang[i] = rand16();
                    arg0->fade[i] = 0;
                    arg0->on[i] = 1;
                    arg0->cnt[i] = 0;
                    arg0->vel[i] = e->vel;
                }
            }
        } else {
            fx_timer_tick(&arg0->time, arg2);
            return 0;
        }
    }
    fx_timer_tick(&arg0->time, arg2);
    if ((arg0->time & 3) >= 2) {
        fx_sprite_from_def(arg0->spr, &D_800D5CC8[e->spr2], arg2);
    } else {
        fx_sprite_from_def(arg0->spr, &D_800D5CC8[e->spr1], arg2);
    }
    if ((s16)p->z == 0) {
        return 0;
    }
    scale = (s16)(0x12C000 / ((s16)p->z >> 2));
    ret = 1;
    for (i = 0; i < 16; i++) {
        if (arg0->on[i] != 0 && arg0->pos[i] != 0) {
            ret = 0;
            if (special_fx_is_frozen(arg2) == 0) {
                if (arg0->cnt[i] < e->t0 + e->t1 + e->t2 + e->t3) {
                    if (arg0->cnt[i] >= e->t0 + e->t1 + e->t2) {
                        if (arg0->fade[i] > e->step) {
                            arg0->fade[i] -= e->step;
                        } else {
                            arg0->fade[i] = 0;
                        }
                    } else if (arg0->cnt[i] < e->t0 + e->t1) {
                        if (arg0->cnt[i] >= e->t0) {
                            if (arg0->fade[i] + e->step > e->max) {
                                arg0->fade[i] += e->max;
                            } else {
                                arg0->fade[i] += e->step;
                            }
                        } else {
                            arg0->cnt[i]++;
                            continue;
                        }
                    }
                }
                arg0->cnt[i]++;
            }
            arg0->vel[i] = e->acc * arg0->cnt[i] + e->vel;
            arg0->pos[i] = (D_800D41BC[i].a << 12) - ((e->acc * arg0->cnt[i] * arg0->cnt[i] >> 1) + e->vel * arg0->cnt[i]);
            h = arg0->pos[i];
            if (h < 0) {
                arg0->pos[i] = 0;
                arg0->on[i] = 0;
                continue;
            }
            ang = arg0->ang[i];
            arg0->spr->scalex = arg0->spr->scaley = scale * D_800D41AC[i] * 8 / ((arg0->cnt[i] + 1) * 100);
            if (((s16)p->z >> 5) > 0) {
                arg0->spr->x = (h >> 12) * rcos_v3(ang) >> 12;
                arg0->spr->y = (h >> 12) * rsin(ang) >> 12;
                arg0->spr->x = p->x + arg0->spr->x * 75 / ((s16)p->z >> 5);
                arg0->spr->y = p->y + arg0->spr->y * 75 / ((s16)p->z >> 5);
                arg0->spr->r = arg0->spr->g = arg0->spr->b = arg0->fade[i];
                GsSortSprite_v3(arg0->spr, &D_800ECE48[D_800E9628], ((s16)p->z >> 5) - 1);
            }
        }
    }
    return ret;
}
