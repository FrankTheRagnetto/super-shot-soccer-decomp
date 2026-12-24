/* shotfx_ball_trail_draw - Draws, each frame, the glowing trail of pictures left behind the ball during a special shot, dimmer the older they are, then lets it shrink away and says when it is gone. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct {
    u32 length; u32 org; u32 offset; u32 point; u32 tag;
} GsOT;
typedef struct {
    u32 attribute; s16 x, y; u16 w, h; u16 tpage; u8 u, v; s16 cx, cy;
    u8 r, g, b; u8 pad; s16 mx, my; s16 scalex, scaley; s32 rotate;
} GsSPRITE;
typedef struct { s32 vx, vy, vz; } Pos;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 x, y, z; } Scr;
typedef struct { u16 a, b; s16 sx, sy; u16 pad8; u16 frame; u8 alpha; u8 fade; u16 padE; } Ent;
typedef struct { u8 pad[0x18]; s32 x, y, z; } Ball;
typedef struct {
    GsSPRITE *spr;
    MATRIX *m;
    Pos trail[16];
    u16 timer;
    u8 done;
    u8 n;
    u8 max;
} W;
extern s32 D_800F0FA8;
extern MATRIX D_800FBE18;
extern Ent D_800D4488[];
extern Ball D_800F9428;
extern u8 D_800D5CC8[][0x14];
extern s32 D_800E9628;
extern GsOT D_800ECE48[];
void fx_timer_tick(u16 *, u8);
s32 special_fx_is_frozen(u8);
void fx_sprite_from_def();
void memset();
void matrix_set_translation();
void matrix_compose_gte();
void matrix_position_get();
void point_project_to_screen();
void GsSortSprite_v3(GsSPRITE *, GsOT *, u16);

s32 shotfx_ball_trail_draw(W *w, u8 id, u8 arg2)
{
    GsSPRITE spr;
    Pos v;
    VECTOR out;
    Scr s;
    Ent *e;
    Ball *ball;
    void *f;
    s32 i;
    s32 pri;
    Pos *p;

    ball = &D_800F9428;
    e = &D_800D4488[id];
    if (w->timer < e->a + e->b) {
        if (w->timer < e->a) {
            fx_timer_tick(&w->timer, arg2);
            return 0;
        }
    } else {
        w->done = 1;
    }
    if (special_fx_is_frozen(arg2) == 0) {
        if (w->done == 0) {
            if (w->n < 15) {
                w->max = w->n = w->n + 1;
            }
            for (i = w->n - 1; i > 0; i--) {
                w->trail[i].vx = w->trail[i - 1].vx;
                w->trail[i].vy = w->trail[i - 1].vy;
                w->trail[i].vz = w->trail[i - 1].vz;
            }
            w->trail[0].vx = ball->x >> 12;
            w->trail[0].vy = (-ball->z >> 12) - 15;
            w->trail[0].vz = ball->y >> 12;
        } else {
            if (w->n == 0) {
                return 1;
            }
            w->n--;
        }
    }
    f = D_800D5CC8[e->frame];
    fx_sprite_from_def(&spr, f, arg2);
    fx_sprite_from_def(w->spr, f, arg2);
    w->spr->r = w->spr->g = w->spr->b = 0xFF;
    for (i = 1; i < w->n; i++) {
        v.vx = w->trail[i].vx;
        v.vy = w->trail[i].vy;
        v.vz = w->trail[i].vz;
        memset(w->m, 0, 0x20);
        matrix_set_translation(w->m, &v);
        matrix_compose_gte(&D_800FBE18, w->m, w->m);
        matrix_position_get(w->m, &out);
        point_project_to_screen(&out, &s, D_800F0FA8);
        if (s.z != 0) {
            w->spr->x = s.x;
            w->spr->y = s.y;
            w->spr->r = e->alpha - (i + (w->max - w->n)) * e->fade;
            w->spr->g = w->spr->b = w->spr->r;
            if ((s.z >> 4) > 0) {
                w->spr->scalex = e->sx * 1000 / (s.z >> 4);
                w->spr->scaley = e->sy * 1000 / (s.z >> 4);
            }
            w->spr->rotate = 0;
            if ((s.z >> 5) - 1 > 0) {
                GsSortSprite_v3(w->spr, &D_800ECE48[D_800E9628], (s.z >> 5) - 1);
            }
        }
    }
    fx_timer_tick(&w->timer, arg2);
    return 0;
}
