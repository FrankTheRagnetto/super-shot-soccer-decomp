/* shotfx_screen_flash - Makes the whole screen flash white during a special shot: fades in, holds, fades out. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u32 length; u32 org; u32 offset; u32 point; u32 tag; } GsOT;
typedef struct { u32 attribute; s16 x, y; u16 w, h; u8 r, g, b; } GsBOXF;
typedef struct { u16 a; u16 b; u16 c; u16 d; } Fade;
typedef struct { GsBOXF *box; u16 t; } FadeWork;

extern Fade D_800D53B8[];
extern s32 D_800E9628;
extern GsOT D_800ECE48[];

void GsSortBoxFill();
void fx_timer_tick();

s32 shotfx_screen_flash(FadeWork *w, u8 idx, u8 arg2) {
    Fade *e;
    u16 a, b, d, t;
    s32 ab, abc;
    u8 col;

    e = &D_800D53B8[idx];
    a = e->a;
    b = e->b;
    d = e->d;
    t = w->t;
    ab = a + b;
    abc = ab + e->c;
    if (t >= abc + d) {
        return 1;
    }
    if (t >= abc) {
        col = ~((u16)(t - abc) * 0xFF / d);
    } else if (t >= ab) {
        col = 0xFF;
    } else {
        if (t < a) {
            goto skip;
        }
        col = (u16)(t - a) * 0xFF / b;
    }
    w->box->x = -0xC0;
    w->box->y = -0x78;
    w->box->w = 0x180;
    w->box->h = 0xF0;
    w->box->r = w->box->g = w->box->b = col;
    w->box->attribute = 0x60000000;
    GsSortBoxFill(w->box, &D_800ECE48[D_800E9628], 0);
skip:
    fx_timer_tick(&w->t, arg2);
    return 0;
}
