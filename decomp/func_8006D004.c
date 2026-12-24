/* fx_ball_glow_step - Draws for one frame the flat glowing picture of special-shot effect kind 7 on the ball (or a fixed spot), growing and fading between two sizes and brightnesses, and says when it is finished. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct {
    u32 attribute; s16 x, y; u16 w, h; u16 tpage; u8 u, v; s16 cx, cy;
    u8 r, g, b; s16 mx, my; s16 scalex, scaley; s32 rotate;
} GsSPRITE;
typedef struct { u8 pad[0x14]; } GsOT;
typedef struct { u16 a, b, c; } Pos3;
typedef struct {
    u16 t0; u16 dur; u16 d2; u16 frame;
    s32 a; s32 b;
    u8 c0; u8 c1; u8 rot; u8 fixed;
} Anim;
typedef struct { GsSPRITE *spr; u16 time; } Fx;
typedef struct { u8 pad[0x14]; } SpriteFrame;
extern Anim D_800D5268[];
extern SpriteFrame D_800D5CC8[];
extern u16 D_800FC404;
extern s32 D_800E9628;
extern GsOT D_800ECE48[];
void * object_screen_pos_get(u8);
void fx_timer_tick(u16 *, u8);
void fx_sprite_from_def(GsSPRITE *, SpriteFrame *, s32);
int GsSortSprite_v3();

s32 fx_ball_glow_step(Fx *arg0, u8 arg1, u8 arg2) {
    u16 sf[3];
    u16 *src;
    s32 i;
    Anim *e;
    u16 t;
    u16 dt;
    s32 s;
    u8 c;

    e = &D_800D5268[arg1];
    t = arg0->time;
    if (t >= e->t0 + e->dur + e->d2) {
        return 1;
    }
    if (t >= e->t0 + e->dur) {
        s = e->b;
        c = e->c1;
    } else if (t < e->t0) {
        fx_timer_tick(&arg0->time, arg2);
        return 0;
    } else {
        dt = t - e->t0;
        s = e->a + (e->b - e->a) * dt / e->dur;
        c = e->c0 + (e->c1 - e->c0) * dt / e->dur;
    }
    if (e->fixed != 0) {
        src = &D_800FC404;
        for (i = 0; i < 3; i++) {
            sf[i] = src[i];
        }
    } else {
        src = object_screen_pos_get(0x17);
        for (i = 0; i < 3; i++) {
            sf[i] = src[i];
        }
    }
    if (((s16)sf[2] >> 5) - 1 > 0) {
        fx_sprite_from_def(arg0->spr, &D_800D5CC8[e->frame], arg2);
        arg0->spr->x = sf[0];
        arg0->spr->y = sf[1];
        arg0->spr->scalex = arg0->spr->scaley = s;
        arg0->spr->r = arg0->spr->g = arg0->spr->b = c;
        if (e->rot != 0) {
            arg0->spr->rotate = arg0->time * 0x16800;
        } else {
            arg0->spr->rotate = 0;
        }
        GsSortSprite_v3(arg0->spr, &D_800ECE48[D_800E9628], (u16)(((s16)sf[2] >> 5) - 1));
    }
    fx_timer_tick(&arg0->time, arg2);
    return 0;
}
