/* fx31_catch_burst_draw - Draws, each frame, up to three copies of a glowing picture in front of the goalkeeper, each starting a little after the other, shrinking and brightening until they merge into one; goalkeeper special kind 31. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { u16 vx, vy, vz, pad; } SV;
typedef struct {
    u32 attribute; s16 x, y; u16 w, h; u16 tpage; u8 u, v; s16 cx, cy;
    u8 r, g, b; s16 mx, my; s16 scalex, scaley; s32 rotate;
} GsSPRITE;
typedef struct { u32 length; u32 org; u32 offset; u32 point; u32 tag; } GsOT;
typedef struct SpriteFrame {
    u32 attribute; u16 w; u16 h; u16 clut_x; u16 clut_y; u16 mx; u16 my; u8 u; u8 v; u8 pad12[2];
} SpriteFrame;
typedef struct { u16 start, life, gap, stay, out, s0, s1, frame; } Seq;
typedef struct {
    u8 pad0[0x98];
    u16 t;
    u8 on;
    u8 pad9B;
} Sub;
typedef struct {
    GsSPRITE *spr;
    MATRIX *m0;
    MATRIX *m1;
    VECTOR *v;
    MATRIX *m10;
    MATRIX mat;
    s16 px, py, pz;
    u8 pad3A[2];
    Sub sub[3];
    u16 t;
    u8 who;
} W;
typedef struct {
    u8 pad0[0x18];
    s32 x, y, z;
    u8 pad24[0xDC];
} Obj;

extern Obj D_800F7D28[];
extern Seq D_800D52DC[];
extern s32 D_800F0FA8;
extern MATRIX D_800FBE18;
extern SpriteFrame D_800D5CC8[];
extern GsOT D_800ECE48[];
extern s32 D_800E9628;
u8 player_attack_dir();
void fx_timer_tick(u16 *, u8);
void fx_sprite_from_def(GsSPRITE *, SpriteFrame *, s32);
void matrix_set_translation();
void matrix_compose_gte();
void matrix_position_get();
void point_project_to_screen();
void GsSortSprite_v3(GsSPRITE *, GsOT *, u16);

s32 fx31_catch_burst_draw(W *w, u8 arg1, u8 arg2) {
    SV sv;
    Seq *e;
    Obj *p;
    Sub *q;
    s32 idx;
    s32 off;
    s32 i;
    u16 scale;
    u16 t;
    u8 mode;
    u8 col;

    idx = 0;
    e = &D_800D52DC[arg1];
    if (w->who >= 11) {
        idx = 11;
    }
    p = &D_800F7D28[idx];
    if (player_attack_dir(idx) == 1) {
        off = -200;
    } else {
        off = 200;
    }
    if (w->t >= e->start + e->gap * 2 + e->life + e->out) {
        return 1;
    }
    if (w->t >= e->start + e->gap * 2 + e->life + e->stay || w->t >= e->start + e->gap * 2 + e->life) {
        scale = e->s1;
        mode = 1;
    } else if (w->t >= e->start) {
        t = w->t - e->start;
        if (t >= e->gap * 2) {
            w->sub[2].on = 1;
        } else if (t >= e->gap) {
            w->sub[1].on = 1;
        } else if (t == 0) {
            w->sub[0].on = 1;
        }
        mode = 0;
    } else {
        w->px = off + (p->x >> 12);
        w->py = -p->z >> 12;
        w->pz = p->y >> 12;
        fx_timer_tick(&w->t, arg2);
        return 0;
    }
    *w->m1 = D_800FBE18;
    fx_sprite_from_def(w->spr, &D_800D5CC8[e->frame], arg2);
    w->v->vx = w->px;
    w->v->vy = -100;
    w->v->vz = w->pz;
    *w->m0 = w->mat;
    matrix_set_translation(w->m0, w->v);
    matrix_compose_gte(w->m1, w->m0, w->m0);
    matrix_position_get(w->m0, w->m10);
    point_project_to_screen(w->m10, &sv, D_800F0FA8);
    switch (mode) {
    case 0:
        for (i = 0, q = w->sub; i < 3; i++, q++) {
            if (q->on != 0) {
                if (q->t >= e->life) {
                    scale = e->s1;
                    col = 0xFF;
                } else if (e->life != 0) {
                    scale = e->s0 + (e->s1 - e->s0) * q->t / e->life;
                    col = q->t * 255 / e->life;
                } else {
                    scale = 100;
                    col = 0xFF;
                }
                if ((s16)sv.vz >> 5 > 0) {
                    w->spr->x = sv.vx;
                    w->spr->y = sv.vy;
                    w->spr->rotate = 0;
                    w->spr->scalex = w->spr->scaley = (scale << 12) / ((s16)sv.vz >> 5);
                    w->spr->r = w->spr->g = w->spr->b = col;
                    GsSortSprite_v3(w->spr, &D_800ECE48[D_800E9628], (s16)sv.vz >> 5);
                }
                fx_timer_tick(&q->t, arg2);
            }
        }
        break;
    case 1:
        if ((s16)sv.vz >> 5 > 0) {
            w->spr->x = sv.vx;
            w->spr->y = sv.vy;
            w->spr->rotate = 0;
            w->spr->scalex = w->spr->scaley = (scale << 12) / ((s16)sv.vz >> 5);
            w->spr->r = w->spr->g = w->spr->b = 0x80;
            GsSortSprite_v3(w->spr, &D_800ECE48[D_800E9628], (s16)sv.vz >> 5);
        }
        break;
    }
    fx_timer_tick(&w->t, arg2);
    return 0;
}
