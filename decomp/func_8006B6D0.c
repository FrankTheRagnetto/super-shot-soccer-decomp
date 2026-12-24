/* fx14_flipbook_draw - Plays, picture by picture, the small animation of special-shot kind 14 on the spot where the player stood, and says when it is finished. */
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
typedef struct { u16 start; u16 len; u8 anim; u8 pad; } Seq;
typedef struct { u8 n; u8 pad; u8 dur[6]; u16 frame[1]; } Anim;
typedef struct {
    MATRIX *m0;
    MATRIX *m1;
    VECTOR *v;
    s32 pad0C;
    MATRIX *m10;
    GsSPRITE *spr;
    MATRIX mat;
    s16 px, py, pz;
    u16 t;
    u16 cnt;
    u8 idx;
} W;

extern s32 D_800F0FA8;
extern MATRIX D_800FBE18;
extern Seq D_800D5210[];
extern SpriteFrame D_800D5CC8[];
extern GsOT D_800ECE48[];
extern s32 D_800E9628;
void fx_timer_tick(u16 *, u8);
s32 special_fx_is_frozen(u8);
void fx_sprite_from_def(GsSPRITE *, SpriteFrame *, s32);
Anim *sprite_anim_get(unsigned int);
void matrix_set_translation();
void matrix_compose_gte();
void matrix_position_get();
void point_project_to_screen();
void GsSortSprite_v3(GsSPRITE *, GsOT *, u16);

s32 fx14_flipbook_draw(W *w, u8 arg1, u8 arg2) {
    Seq *e;
    Anim *an;
    s32 pad[2];
    SV sv;

    e = &D_800D5210[arg1];
    an = sprite_anim_get(e->anim);
    if (w->t >= e->start + e->len) {
        return 1;
    }
    {
        if (w->t < e->start) {
            fx_timer_tick(&w->t, arg2);
            return 0;
        }
        {
            *w->m1 = D_800FBE18;
            *w->m0 = w->mat;
            w->v->vx = w->px;
            w->v->vy = w->py;
            w->v->vz = w->pz;
            matrix_set_translation(w->m0, w->v);
            matrix_compose_gte(w->m1, w->m0, w->m0);
            matrix_position_get(w->m0, w->m10);
            point_project_to_screen(w->m10, &sv, D_800F0FA8);
            fx_sprite_from_def(w->spr, &D_800D5CC8[an->frame[w->idx]], arg2);
            if ((s16)sv.vz >> 5 > 0) {
                w->spr->x = sv.vx;
                w->spr->y = sv.vy;
                w->spr->scalex = w->spr->scaley = 0xFA000 / ((s16)sv.vz >> 5);
                w->spr->r = w->spr->g = w->spr->b = 0x80;
                w->spr->rotate = 0;
                GsSortSprite_v3(w->spr, &D_800ECE48[D_800E9628], (s16)sv.vz >> 5);
            }
            if (special_fx_is_frozen(arg2) == 0) {
                w->cnt++;
                if (w->cnt >= an->dur[w->idx]) {
                    w->cnt = 0;
                    w->idx++;
                    if (w->idx >= an->n) {
                        return 1;
                    }
                }
            }
        }
        fx_timer_tick(&w->t, arg2);
        return 0;
    }
}
