/* shotfx_spark_stream_draw - Draws, each frame, a stream of up to 30 particles coming from the ball or from the player's foot, each drifting, fading and changing size, and says when the last one has gone. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct {
    u32 length; u32 org; u32 offset; u32 point; u32 tag;
} GsOT;
typedef struct {
    u32 attribute; s16 x, y; u16 w, h, tpage; u8 u, v; s16 cx, cy;
    u8 r, g, b; s16 mx, my; s16 scalex, scaley; s32 rotate;
} GsSPRITE;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 spin; SVECTOR rot;
    u8 pad10[0x18 - 0x10];
    s32 x; s32 y; s32 z;
    u8 pad24[0x100 - 0x24];
} Obj;
typedef struct SpriteFrame {
    u32 attribute; u16 w; u16 h; u16 clut_x; u16 clut_y; u16 mx; u16 my; u8 u; u8 v; u8 pad12[2];
} SpriteFrame;
extern SpriteFrame D_800D5CC8[];
extern Obj D_800F7D28[24];
extern Obj D_800F9428;
typedef struct {
    u16 a; u16 b; u16 spr; u16 life; u8 pad8[4]; s32 c; s32 d; u8 rate; u8 col; u8 on; u8 pad17;
} Mode;
extern Mode D_800D4E64[];
extern MATRIX D_800FBE18;
extern MATRIX D_800D0CF8[];
extern VECTOR D_800DB384[];
extern SVECTOR D_800FA660[][15];
extern VECTOR D_800FB128[];
extern s32 D_800F0FA8;
extern s32 D_800E9628;
extern GsOT D_800ECE48[];
typedef struct {
    s16 x, y, z; s16 vx, vy, vz; s16 unkC; u16 t; u8 col; u8 alive; u8 pad12[2];
} Part;
typedef struct {
    GsSPRITE *spr;
    MATRIX *m0; MATRIX *m1; MATRIX *m2; MATRIX *m3; MATRIX *m4; MATRIX *m5;
    VECTOR *vec; VECTOR *out;
    Part parts[30];
    MATRIX mat;
    u16 sv[3];
    u16 cnt;
    u8 count;
    u8 pad2A5;
    u8 who;
} Ent;
void fx_timer_tick(u16 *, u8);
s32 special_fx_is_frozen(u8);
void fx_sprite_from_def();
void fx_particle_init_jitter(void *, u16 *, u8);
u8 rand_byte(void);
void matrix_set_translation();
int RotMatrixZYX_gte();
void matrix_compose_gte();
void matrix_position_get();
void point_project_to_screen();
void GsSortSprite_v3();

s32 shotfx_spark_stream_draw(Ent *e, u8 mode, u8 side)
{
    SVECTOR pos;
    SVECTOR scr;
    Mode *t;
    Obj *p;
    SVECTOR *r;
    VECTOR *o;
    Part *q;
    u32 a;
    s32 s;
    u8 k;
    s32 j;
    s32 i;
    s32 all;

    *e->m1 = D_800FBE18;
    t = &D_800D4E64[mode];
    if (t->on != 0) {
        p = &D_800F7D28[e->who];
        e->vec->vx = p->x >> 12;
        e->vec->vy = 0;
        e->vec->vz = p->y >> 12;
        *e->m0 = e->mat;
        *e->m1 = D_800FBE18;
        *e->m2 = e->mat;
        *e->m3 = e->mat;
        *e->m4 = e->mat;
        *e->m5 = e->mat;
        matrix_set_translation(e->m0, e->vec);
        matrix_set_translation(e->m2, &D_800FB128[e->who]);
        matrix_set_translation(e->m3, &D_800DB384[0]);
        matrix_set_translation(e->m4, &D_800DB384[1]);
        matrix_set_translation(e->m5, &D_800DB384[2]);
        RotMatrixZYX_gte(&p->rot, e->m0);
        r = D_800FA660[e->who];
        r += 8;
        RotMatrixZYX_gte(r++, e->m2);
        RotMatrixZYX_gte(r++, e->m3);
        RotMatrixZYX_gte(r++, e->m4);
        RotMatrixZYX_gte(r, e->m5);
        matrix_compose_gte(e->m0, &D_800D0CF8[e->who], e->m0);
        matrix_compose_gte(e->m0, e->m2, e->m0);
        matrix_compose_gte(e->m0, e->m3, e->m0);
        matrix_compose_gte(e->m0, e->m4, e->m0);
        matrix_compose_gte(e->m0, e->m5, e->m0);
        matrix_position_get(e->m0, e->out);
        o = e->out;
        pos.vx = o->vx >> 12;
        pos.vy = o->vy >> 12;
        pos.vz = o->vz >> 12;
    } else {
        p = &D_800F9428;
        pos.vx = p->x >> 12;
        pos.vy = (-p->z >> 12) - 15;
        pos.vz = p->y >> 12;
    }
    fx_sprite_from_def(e->spr, &D_800D5CC8[t->spr], side);
    a = t->a;
    s = a + t->b;
    if (e->cnt < s) {
        if (e->cnt < a) {
            e->sv[0] = pos.vx;
            e->sv[1] = pos.vy;
            e->sv[2] = pos.vz;
            fx_timer_tick(&e->cnt, side);
            return 0;
        }
        if (special_fx_is_frozen(side) == 0) {
            if (t->rate == 0) {
                if ((e->cnt - t->a) & 1) {
                    k = 0;
                } else {
                    k = 1;
                }
            } else if (t->rate == 1) {
                k = 1;
            } else {
                k = rand_byte() % t->rate;
                if (k == 0) {
                    k++;
                }
            }
            for (j = 0; j < k; j++) {
                if (e->count + 1 >= 30) {
                    goto done;
                }
                for (i = 0; i < 30; i++) {
                    if (e->parts[i].alive == 0) {
                        fx_particle_init_jitter(&e->parts[i], e->sv, mode);
                        e->count++;
                        break;
                    }
                }
            }
        }
    }
done:
    all = 1;
    for (j = 0, q = e->parts; j < 30; j++, q++) {
        if (q->t >= t->life) {
            q->alive = 0;
            if (e->count != 0) {
                e->count--;
            }
        }
        if (q->alive != 0) {
            all = 0;
            q->col = t->col - (t->col * q->t) / t->life;
            e->vec->vx = q->x + q->vx * q->t;
            e->vec->vy = q->y + q->vy * q->t;
            e->vec->vz = q->z + q->vz * q->t;
            *e->m0 = e->mat;
            matrix_set_translation(e->m0, e->vec);
            matrix_compose_gte(e->m1, e->m0, e->m0);
            matrix_position_get(e->m0, e->out);
            point_project_to_screen(e->out, &scr, D_800F0FA8);
            if ((scr.vz >> 5) > 0) {
                e->spr->x = scr.vx;
                e->spr->y = scr.vy;
                e->spr->r = e->spr->g = e->spr->b = q->col;
                e->spr->mx = e->spr->w >> 1;
                e->spr->my = e->spr->h >> 1;
                e->spr->rotate = 0;
                e->spr->scalex = e->spr->scaley = t->c + ((t->d - t->c) * q->t) / t->life;
                GsSortSprite_v3(e->spr, &D_800ECE48[D_800E9628], (u16)(scr.vz >> 5));
            }
            fx_timer_tick(&q->t, side);
        }
    }
    if (all != 0) {
        return 1;
    }
    e->sv[0] = pos.vx;
    e->sv[1] = pos.vy;
    e->sv[2] = pos.vz;
    fx_timer_tick(&e->cnt, side);
    return 0;
}
