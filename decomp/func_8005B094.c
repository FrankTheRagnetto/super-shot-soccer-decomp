/* shotfx_ball_sparkle_draw - Draws, each frame, a flickering sparkle on the ball, picking one of four pictures at random (or none) with a random turn and a size that changes over time, and says when it is finished. */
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

typedef struct {
    u32 attribute;
    u16 w, h;
    u16 clut_x, clut_y;
    u16 mx, my;
    u8 u, v;
    u8 pad12[2];
} SpriteFrame;

typedef struct {
    u16 start;
    u16 len;
    u16 hold;
    u16 pad06;
    s32 from;
    s32 to;
    u16 frame[4];
} Anim;

typedef struct {
    GsSPRITE *spr;
    u16 time;
    u8 cur;
    u8 prev;
} Fx;

extern Anim D_800D463C[];
extern SpriteFrame D_800D5CC8[];
extern s32 D_800E9628;
extern GsOT D_800ECE48[];

int special_fx_is_frozen();
u32 rand_byte();
u16 *object_screen_pos_get();
int fx_sprite_from_def();
u32 rand16();
int GsSortSprite_v3();
int fx_timer_tick();

s32 shotfx_ball_sparkle_draw(Fx *arg0, u8 arg1, u8 arg2) {
    Anim *a;
    s32 val;
    u8 r;
    u16 *p;
    GsSPRITE *spr;
    s32 scale;
    u16 t;
    u16 dt;

    a = &D_800D463C[arg1];
    t = arg0->time;
    if (t >= a->start + a->len + a->hold) {
        return 1;
    }
    if (t >= a->start + a->len) {
        val = a->to;
    } else if (t < a->start) {
        fx_timer_tick(&arg0->time, arg2);
        return 0;
    } else {
        dt = t - a->start;
        val = a->from + (a->to - a->from) * dt / a->len;
    }
    if (special_fx_is_frozen(arg2) == 0) {
        r = rand_byte() % 6;
        arg0->cur = r;
        if (arg0->prev == r) {
            fx_timer_tick(&arg0->time, arg2);
            return 0;
        }
    } else {
        r = arg0->cur;
    }
    if (r < 4) {
        p = object_screen_pos_get(0x17);
        if (((s16)p[2] >> 5) - 1 > 0) {
            fx_sprite_from_def(arg0->spr, &D_800D5CC8[a->frame[r]], arg2);
            arg0->spr->x = p[0];
            arg0->spr->y = p[1];
            spr = arg0->spr;
            scale = (val << 12) / (((s16)p[2] >> 4) - 1);
            spr->scaley = scale;
            spr->scalex = scale;
            arg0->spr->rotate = (u16)(rand16() % 360) << 12;
            GsSortSprite_v3(arg0->spr, &D_800ECE48[D_800E9628], (u16)(((s16)p[2] >> 5) - 1));
        }
        arg0->prev = r;
    }
    fx_timer_tick(&arg0->time, arg2);
    return 0;
}
