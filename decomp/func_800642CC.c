/* fx26_scrolling_tiles_draw - Draws, each frame, the big tiled picture sweeping sideways across the whole screen during special move kind 26, fading in and out, and says when it is finished. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage;
    s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } POLY_FT4;
typedef struct { unsigned addr : 24; unsigned len : 8; u8 r0, g0, b0, code; } P_TAG;
#define setaddr(p, _addr) (((P_TAG *)(p))->addr = (u32)(_addr))
#define getaddr(p) (u32)(((P_TAG *)(p))->addr)
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, p)
typedef struct {
    u32 attribute; s16 x, y; u16 w, h; u16 tpage; u8 u, v; s16 cx, cy;
    u8 r, g, b; u8 pad; s16 mx, my; s16 scalex, scaley; s32 rotate;
} GsSPRITE;
typedef struct { s16 vx, vy; } DVECTOR;
typedef struct { u16 a, b, c, d; s32 speed; u16 frame; u16 pad; } Fade;
typedef struct {
    GsSPRITE *spr;
    POLY_FT4 p[2][3][3];
    s32 x2D4;
    s32 x2D8;
    u16 x2DC;
    u8 x2DE;
} W;
extern s16 D_801029BA;
extern Fade D_800D4BC4[];
extern s32 D_800E9628;
extern u8 D_800ECE78[][0x2000];
extern u8 D_800D5CC8[][0x14];
u8 player_attack_dir(short);
void fx_timer_tick(u16 *, u8);
void fx_sprite_from_def();
int rcos_v3();
int fixed_mul();

s32 fx26_scrolling_tiles_draw(W *w, u8 id, u8 arg2)
{
    u32 *ot;
    DVECTOR pos;
    u8 alpha;
    s32 a, b;
    s16 q0, q1;
    s32 i, j;
    POLY_FT4 *p;
    Fade *e;

    e = &D_800D4BC4[id];
    ot = (u32 *)D_800ECE78[D_800E9628];
    alpha = 0x60;
    if (w->x2DC >= e->a + e->b + e->c + e->d) {
        return 1;
    }
    if (w->x2DC >= e->a + e->b + e->c) {
        if (e->d != 0) {
            alpha = 0x60 - (w->x2DC - (e->a + e->b + e->c)) * 0x60 / e->d;
        }
    } else if (w->x2DC < e->a + e->b) {
        if (w->x2DC < e->a) {
            fx_timer_tick(&w->x2DC, arg2);
            return 0;
        }
        if (e->b != 0) {
            alpha = (w->x2DC - e->a) * 0x60 / e->b;
        }
    }
    e = &D_800D4BC4[id];
    fx_sprite_from_def(w->spr, D_800D5CC8[e->frame], arg2);
    w->spr->r = w->spr->g = w->spr->b = 0xFF;
    w->spr->rotate = 0;
    w->spr->scalex = w->spr->scaley = 0x1000;
    if (player_attack_dir(w->x2DE) == 0) {
        w->x2D4 = w->x2D4 + fixed_mul(e->speed, rcos_v3(D_801029BA));
    } else {
        w->x2D4 = w->x2D4 - fixed_mul(e->speed, rcos_v3(D_801029BA));
    }
    a = w->x2D4 = w->x2D4 % 0xC0000;
    b = a + 0x60000;
    b = b % 0xC0000;
    if (a < 0) a += 0xC0000;
    if (b < 0) b += 0xC0000;
    q0 = a >> 12;
    q1 = b >> 12;
    w->spr->my = 0;
    pos.vy = -0x78;
    for (i = 0; i < 3; i++) {
        if (i == 1) {
            pos.vx = q1;
        } else {
            pos.vx = q0;
        }
        for (j = 0; j < 3; j++) {
            w->p[D_800E9628][i][j].r0 = w->p[D_800E9628][i][j].g0 = w->p[D_800E9628][i][j].b0 = alpha;
            w->p[D_800E9628][i][j].y0 = pos.vy;
            w->p[D_800E9628][i][j].x0 = pos.vx;
            w->p[D_800E9628][i][j].y2 = pos.vy;
            w->p[D_800E9628][i][j].x2 = pos.vx + 0xC0;
            w->p[D_800E9628][i][j].y1 = pos.vy + 0x50;
            w->p[D_800E9628][i][j].x1 = pos.vx;
            w->p[D_800E9628][i][j].y3 = pos.vy + 0x50;
            w->p[D_800E9628][i][j].x3 = pos.vx + 0xC0;
            addPrim(ot, &w->p[D_800E9628][i][j]);
            pos.vx -= 0xC0;
        }
        pos.vy += 0x50;
    }
    fx_timer_tick(&w->x2DC, arg2);
    return 0;
}
