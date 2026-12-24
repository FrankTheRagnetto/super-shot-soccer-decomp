/* shotfx_ground_puffs_draw - Draws, each frame, four small animated pictures that pop up one after the other on the ground around the player during special-shot kind 15, and says when all have played. */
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
typedef struct {
    u16 start; u16 len; u16 at[4]; u16 rad[4]; s16 ang[4]; u16 scale[4]; u8 anim; u8 pad;
} Def;
typedef struct { u8 n; u8 pad; u8 dur[6]; u16 frame[1]; } Anim;
typedef struct {
    u16 cnt; u8 idx; u8 n; u8 pad4[2];
    s16 x, y, z;
    u16 t; u8 on; u8 done;
} Part;
typedef struct {
    MATRIX *m0;
    MATRIX *m1;
    VECTOR *v;
    MATRIX *mc;
    GsSPRITE *spr;
    MATRIX mat;
    Part p[4];
    s16 ang;
    u16 t;
    u8 who;
} W;
typedef struct {
    u16 flags; u8 pad2[6]; s16 x8, xA, xC, xE, x10, x12; u8 pad14[4]; s32 px, py, pz; u8 pad24[0xDC];
} Obj;

extern s32 D_800F0FA8;
extern MATRIX D_800FBE18;
extern Def D_800D47C4[];
extern SpriteFrame D_800D5CC8[];
extern GsOT D_800ECE48[];
extern s32 D_800E9628;
extern Obj D_800F7D28[];
void fx_timer_tick(u16 *, u8);
s32 special_fx_is_frozen(u8);
void fx_sprite_from_def(GsSPRITE *, SpriteFrame *, s32);
Anim *sprite_anim_get(unsigned int);
void matrix_set_translation();
void matrix_compose_gte();
void matrix_position_get();
void point_project_to_screen();
s32 rcos_v3(s32);
s32 rsin(s32);
void GsSortSprite_v3(GsSPRITE *, GsOT *, u16);

s32 shotfx_ground_puffs_draw(W *w, u8 arg1, u8 arg2) {
    Anim *an;
    Def *e;
    Obj *o;
    Part *p;
    s32 i;
    SV sv;
    u16 n;
    s32 all;

    e = &D_800D47C4[arg1];
    o = &D_800F7D28[w->who];
    an = sprite_anim_get(e->anim);
    if (w->t < e->start + e->len) {
        if (w->t < e->start) {
            fx_timer_tick(&w->t, arg2);
            return 0;
        }
        n = w->t - e->start;
        if (n == 0) {
            w->ang = o->xA;
        }
        for (i = 0, p = w->p; i < 4; i++, p++) {
            if (e->at[i] == n) {
                p->on = 1;
                p->t = 0;
                p->done = 0;
                p->idx = 0;
                p->n = an->n;
                p->x = (o->px >> 12) + ((e->rad[i] * rcos_v3(e->ang[i] + w->ang)) >> 12);
                p->y = 0;
                p->z = (o->py >> 12) - ((e->rad[i] * rsin(e->ang[i] + w->ang)) >> 12);
            }
        }
    }
    *w->m1 = D_800FBE18;
    for (i = 0, p = w->p; i < 4; i++, p++) {
        if (p->on) {
            *w->m0 = w->mat;
            w->v->vx = p->x;
            w->v->vy = p->y;
            w->v->vz = p->z;
            matrix_set_translation(w->m0, w->v);
            matrix_compose_gte(w->m1, w->m0, w->m0);
            matrix_position_get(w->m0, w->mc);
            point_project_to_screen(w->mc, &sv, D_800F0FA8);
            if ((s16)sv.vz >> 5 > 0) {
                fx_sprite_from_def(w->spr, &D_800D5CC8[an->frame[p->idx]], arg2);
                w->spr->x = sv.vx;
                w->spr->y = sv.vy;
                w->spr->r = w->spr->g = w->spr->b = 0xFF;
                w->spr->rotate = 0;
                w->spr->scalex = w->spr->scaley = (e->scale[i] << 11) / ((s16)sv.vz >> 5);
                GsSortSprite_v3(w->spr, &D_800ECE48[D_800E9628], (s16)sv.vz >> 5);
            }
            fx_timer_tick(&p->t, arg2);
            fx_timer_tick(&p->cnt, arg2);
            if (special_fx_is_frozen(arg2) == 0) {
                if (p->cnt > an->dur[p->idx]) {
                    p->cnt = 0;
                    p->idx++;
                    if (p->idx >= p->n) {
                        p->on = 0;
                        p->done = 1;
                    }
                }
            }
        }
    }
    all = 1;
    for (i = 0, p = w->p; i < 4; i++, p++) {
        if (p->done == 0) {
            all = 0;
            break;
        }
    }
    if (all) {
        return 1;
    }
    fx_timer_tick(&w->t, arg2);
    return 0;
}
