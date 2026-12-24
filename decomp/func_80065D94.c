/* shotfx_ring_aura_draw - Draws the glowing five-sided rings that grow and fade around the shooter, his team or the ball during special shots of kinds 13, 22 and 31. (name and description are a best reading, not yet confirmed) */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { u16 a; u8 b; u8 c; } Ent;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0; u8 u0, v0; u16 clut;
    s16 x1, y1; u8 u1, v1; u16 tpage;
    s16 x2, y2; u8 u2, v2; u16 pad1;
} POLY_FT3;
typedef struct {
    POLY_FT3 poly[2][5];
    char pad[0x84];
    Ent ent;
} Grp;
typedef struct { u16 f0, f2, f4, f6, f8, pad; s32 r0; s32 r1; u16 offz; u16 offy; u8 alpha; u8 kind; u8 pad2[2]; } Tbl;
typedef struct { char pad[0xA]; s16 rot; char pad2[0xC]; s32 x; s32 y; s32 z; char pad3[0xDC]; } Pl;
typedef struct {
    MATRIX *m0;
    MATRIX *m1;
    MATRIX *m2;
    MATRIX *m3;
    s32 unk10;
    s32 unk14;
    SVECTOR *rot;
    void *out;
    Grp grp[3];
    MATRIX lm;
    u16 cnt;
    u8 unk59A;
    u8 pl;
} Obj;

extern Tbl D_800D4D4C[];
extern Pl D_800F7D28[];
extern s32 D_800E9628;
extern u32 D_800ECE78[][0x800];
extern MATRIX D_800FBE18;
extern s32 D_800F0FA8;
extern s32 D_800D5950[][3];
int RotMatrixYXZ_gte();
s32 fixed_mul(s32, s32);
void matrix_set_translation(MATRIX *, VECTOR *);
void matrix_compose_gte(MATRIX *, MATRIX *, MATRIX *);
void matrix_position_get(MATRIX *, void *);
void point_project_to_screen(void *, s16 *, s32);
s32 screen_tri_visible(s16 *);
void fx_timer_tick(void *, u8);

typedef struct { unsigned addr : 24; unsigned len : 8; } P_TAG;
#define setaddr(p, _addr) (((P_TAG *)(p))->addr = (u32)(_addr))
#define getaddr(p) (u32)(((P_TAG *)(p))->addr)
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, p)

#define DRAW(G) \
    for (j = 0; j < 6; j++) { \
        v.vx = fixed_mul(D_800D5950[j][0], r) >> 12; \
        v.vy = (fixed_mul(D_800D5950[j][1], r) >> 12) - t->offy; \
        v.vz = (fixed_mul(D_800D5950[j][2], r) >> 12) + t->offz; \
        *p->m0 = p->lm; \
        matrix_set_translation(p->m0, &v); \
        matrix_compose_gte(p->m2, p->m0, p->m0); \
        matrix_compose_gte(p->m3, p->m0, p->m0); \
        matrix_compose_gte(p->m1, p->m0, p->m0); \
        matrix_position_get(p->m0, p->out); \
        point_project_to_screen(p->out, q[j], D_800F0FA8); \
    } \
    for (j = 0; j < 5; j++) { \
        G->poly[D_800E9628][j].x2 = q[0][0]; \
        G->poly[D_800E9628][j].y2 = q[0][1]; \
        z = q[0][2]; \
        G->poly[D_800E9628][j].x0 = q[j + 1][0]; \
        G->poly[D_800E9628][j].y0 = q[j + 1][1]; \
        z = z + q[j + 1][2]; \
        if (j == 4) { \
            G->poly[D_800E9628][j].x1 = q[1][0]; \
            G->poly[D_800E9628][j].y1 = q[1][1]; \
            z = z + q[1][2]; \
        } else { \
            G->poly[D_800E9628][j].x1 = q[j + 2][0]; \
            G->poly[D_800E9628][j].y1 = q[j + 2][1]; \
            z = z + q[j + 2][2]; \
        } \
        G->poly[D_800E9628][j].r0 = alpha; \
        G->poly[D_800E9628][j].g0 = alpha; \
        G->poly[D_800E9628][j].b0 = alpha; \
        q2[0][0] = G->poly[D_800E9628][j].x0; \
        q2[0][1] = G->poly[D_800E9628][j].y0; \
        q2[1][0] = G->poly[D_800E9628][j].x1; \
        q2[1][1] = G->poly[D_800E9628][j].y1; \
        q2[2][0] = G->poly[D_800E9628][j].x2; \
        q2[2][1] = G->poly[D_800E9628][j].y2; \
        if (screen_tri_visible(q2[0]) != 0) { \
            z = z / 3; \
            z = z >> 5; \
            if (z >= 0) { \
                addPrim(&ot[z], &G->poly[D_800E9628][j]); \
            } \
        } \
    }

s32 shotfx_ring_aura_draw(Obj *p, u8 idx, u8 mode)
{
    VECTOR v;
    s32 r;
    s32 state;
    s16 q[6][3];
    s16 q2[4][3];
    Pl *pl;
    Tbl *t;
    u32 *ot;
    s32 e1, e2;
    u16 d;
    u8 alpha;
    s32 i, j;
    s16 z;
    s32 otz;
    s32 f2;

    pl = &D_800F7D28[p->pl];
    t = &D_800D4D4C[idx];
    if (t->kind != 0) {
        if (t->kind != 1) {
            if (p->pl < 11) {
                pl = &D_800F7D28[0];
            } else {
                pl = &D_800F7D28[11];
            }
        }
    } else {
        pl = &D_800F7D28[23];
    }
    ot = D_800ECE78[D_800E9628];
    e1 = t->f0 + t->f4 * 2 + t->f2;
    e2 = e1 + t->f6;
    if (p->cnt >= e2 + t->f8) {
        return 1;
    }
    if (p->cnt >= e2) {
        state = 1;
        d = p->cnt - e2;
        r = t->r0;
        alpha = ~((d * 255) / t->f8);
    } else if (p->cnt >= e1) {
        state = 1;
        r = t->r0;
        alpha = t->alpha;
    } else if (p->cnt < t->f0) {
        goto end;
    } else {
        d = p->cnt - t->f0;
        if (d >= t->f4 * 2) {
            p->grp[2].ent.b = 1;
        } else {
            state = 0;
            if (d < t->f4) {
                goto draw;
            }
            p->grp[1].ent.b = 1;
        }
        state = 0;
    }
draw:
    p->rot->vx = 0;
    p->rot->vy = (pl->rot + 0x800) % 0x1000;
    p->rot->vz = 0;
    *p->m2 = p->lm;
    RotMatrixYXZ_gte(p->rot, p->m2);
    v.vx = pl->x >> 12;
    v.vy = -pl->z >> 12;
    v.vz = pl->y >> 12;
    *p->m3 = p->lm;
    matrix_set_translation(p->m3, &v);
    *p->m1 = D_800FBE18;
    {
    Grp *g;
    switch (state) {
    case 0:
        for (i = 0, g = p->grp; i < 3; i++, g++) {
            if (g->ent.b != 0) {
                if (g->ent.a >= t->f2) {
                    f2 = t->f2;
                    r = t->r0;
                    if (g->ent.a < f2 * 2) {
                        alpha = (t->alpha * (f2 * 2 - g->ent.a)) / f2;
                    } else {
                        g->ent.b = 0;
                        continue;
                    }
                } else {
                    alpha = 0;
                    if (t->f2 != 0) {
                        r = t->r1 + (t->r0 - t->r1) * g->ent.a / t->f2;
                        alpha = (t->alpha * g->ent.a) / t->f2;
                    } else {
                        r = t->r0;
                    }
                }
                DRAW(g)
                fx_timer_tick(&g->ent, mode);
            }
        }
        break;
    case 1:
        g = p->grp;
        DRAW(g)
        break;
    case 2:
        break;
    default:
        return 1;
    }
    }
end:
    fx_timer_tick(&p->cnt, mode);
    return 0;
}
