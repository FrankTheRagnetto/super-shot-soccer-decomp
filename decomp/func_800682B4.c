/* fx27_ray_cone_draw - Draws, each frame, eight flickering beams that spread from a point high above the player's spot down to a circle on the ground and turn slowly, for special-move kind 27, and says when they are finished. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct {
    u32 tag; u8 r0, g0, b0, code;
    s16 x0, y0; u8 u0, v0; u16 clut;
    s16 x1, y1; u8 u1, v1; u16 tpage;
    s16 x2, y2; u8 u2, v2; u16 pad1;
    s16 x3, y3; u8 u3, v3; u16 pad2;
} POLY_FT4;
typedef struct { s16 a[3]; s16 b[3]; } Seg;
typedef struct {
    MATRIX *m0; MATRIX *m4; MATRIX *m8; VECTOR *vC; SVECTOR *sv10; void *m14;
    MATRIX mat;
    POLY_FT4 prim[2][8][5];
    s16 ang[8];
    s16 spd[8];
    u16 rot; s16 cx, cy, cz;
    Seg seg[8];
    u16 timer;
    u16 sel[8];
    u8 pl;
} Obj;
typedef struct { u16 start; u16 len; s32 z; s32 pad8; s32 radius; u16 tbl[6]; } Anim;
typedef struct { u8 pad0[3]; u8 tp; u8 pad4[4]; u8 w; u8 pad9; u16 h; u8 padC[2]; u8 u; u8 v; s16 cx; s16 cy; u8 pad14[0x14]; } TexInfo;
typedef struct { u8 d[0x14]; } TexEnt;
typedef struct { unsigned addr : 24; unsigned len : 8; } P_TAG;
#define setaddr(p, _addr) (((P_TAG *)(p))->addr = (u32)(_addr))
#define getaddr(p) (u32)(((P_TAG *)(p))->addr)
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, p)

extern Anim D_800D5008[];
extern TexEnt D_800D5CC8[];
extern u32 D_800ECE78[2][0x800];
extern s32 D_800E9628;
extern u8 D_800F7D28[][0x100];
extern MATRIX D_800FBE18;
extern s32 D_800F0FA8;

void matrix_set_translation(MATRIX *, VECTOR *);
s32 special_fx_is_frozen(s32);
u32 rand_byte(void);
s32 rcos_v3(s32);
s32 rsin(s32);
s32 fixed_mul(s32, s32);
void fx_sprite_from_def(TexInfo *, TexEnt *, s32);
u16 GetTPage(s32, s32, s32, s32);
u16 GetClut(s32, s32);
void RotMatrixYXZ_gte(SVECTOR *, MATRIX *);
void matrix_compose_gte(MATRIX *, MATRIX *, MATRIX *);
void matrix_position_get(MATRIX *, void *);
void point_project_to_screen(void *, u16 *, s32);
void quad_around_segment(SVECTOR *, u16 *, u16);
s32 screen_quad_visible(s16 *);
void fx_timer_tick(u16 *, s32);

s32 fx27_ray_cone_draw(Obj *p, u8 idx, u8 mode)
{
    s16 unk[4][3];
    TexInfo tex;
    VECTOR tr;
    SVECTOR out[4];
    s16 pts[6][3];
    u16 scr[6][3];
    s16 quad[4][3];
    u16 start, timer;
    s32 i, c, d;
    u8 r;
    u32 *o;
    u8 *pd;
    s32 n0, n1;
    Anim *e;
    u32 *ot;
    s32 t;
    s32 n2, n3, n4, n5, n6;
    s32 j;

    e = &D_800D5008[idx];
    pd = D_800F7D28[p->pl];
    ot = D_800ECE78[D_800E9628];
    if (p->timer >= e->start + e->len) {
        return 1;
    }
    if (p->timer > e->start) {
        t = (s16)(p->timer - e->start);
    } else {
        if (p->timer != e->start) {
            fx_timer_tick(&p->timer, mode);
            return 0;
        }
        t = (s16)(p->timer - e->start);
        p->rot = *(u16 *)(pd + 0xA);
    }
    *p->m4 = D_800FBE18;
    *p->m8 = p->mat;
    tr.vx = 0;
    tr.vy = 0;
    tr.vz = e->z >> 12;
    matrix_set_translation(p->m8, &tr);
    p->sv10->vx = 0;
    p->sv10->vy = p->rot;
    p->sv10->vz = 0;
    for (j = 0; j < 8; j++) {
        if (special_fx_is_frozen(mode) == 0) {
            r = rand_byte() % 3;
            if (r != p->sel[j]) {
                p->sel[j] = r;
            } else {
                p->sel[j] = (r + 1) % 3;
            }
            p->seg[j].a[0] = p->cx;
            p->seg[j].a[1] = p->cy;
            p->seg[j].a[2] = p->cz;
            p->seg[j].b[0] = p->cx + (fixed_mul(e->radius, rcos_v3((p->ang[j] + p->spd[j] * t) % 4096)) >> 12);
            p->seg[j].b[1] = 0;
            p->seg[j].b[2] = p->cz - (fixed_mul(e->radius, rsin((p->ang[j] + p->spd[j] * t) % 4096)) >> 12);
        }
        pts[0][0] = p->seg[j].a[0];
        pts[0][1] = p->seg[j].a[1];
        pts[0][2] = p->seg[j].a[2];
        for (i = 1; i < 5; i++) {
            for (c = 0; c < 3; c++) {
                pts[i][c] = p->seg[j].a[c] + ((p->seg[j].b[c] - p->seg[j].a[c]) * i) / 4;
            }
        }
        pts[5][0] = p->seg[j].b[0];
        pts[5][1] = p->seg[j].b[1];
        pts[5][2] = p->seg[j].b[2];
        fx_sprite_from_def(&tex, &D_800D5CC8[e->tbl[p->sel[j]]], mode);
        for (i = 0; i < 5; i++) {
            p->prim[D_800E9628][j][i].u0 = p->prim[D_800E9628][j][i].u2 = tex.u;
            p->prim[D_800E9628][j][i].u1 = p->prim[D_800E9628][j][i].u3 = tex.u + tex.w - 1;
            p->prim[D_800E9628][j][i].v0 = p->prim[D_800E9628][j][i].v1 = tex.v + tex.h * i / 5;
            p->prim[D_800E9628][j][i].v2 = p->prim[D_800E9628][j][i].v3 = tex.v + (u8)(tex.h * (i + 1) / 5 - 1);
            if (mode == 1) {
                p->prim[D_800E9628][j][i].tpage = GetTPage(tex.tp & 3, 1, 0x300, 0x100);
                p->prim[D_800E9628][j][i].clut = GetClut(tex.cx, tex.cy);
            } else {
                p->prim[D_800E9628][j][i].tpage = GetTPage(tex.tp & 3, 1, 0x340, 0x100);
                p->prim[D_800E9628][j][i].clut = GetClut(tex.cx, tex.cy);
            }
        }
        for (i = 0; i < 6; i++) {
            *p->m0 = p->mat;
            p->vC->vx = pts[i][0];
            p->vC->vy = pts[i][1];
            p->vC->vz = pts[i][2];
            matrix_set_translation(p->m0, p->vC);
            RotMatrixYXZ_gte(p->sv10, p->m0);
            matrix_compose_gte(p->m0, p->m8, p->m0);
            matrix_compose_gte(p->m4, p->m0, p->m0);
            matrix_position_get(p->m0, p->m14);
            point_project_to_screen(p->m14, scr[i], D_800F0FA8);
        }
        for (i = 0; i < 5; i++) {
            if (((s16)scr[i][2] >> 4) > 0) {
                quad_around_segment(out, scr[i], 5000 / ((s16)scr[i][2] >> 4));
                p->prim[D_800E9628][j][i].x0 = out[0].vx;
                p->prim[D_800E9628][j][i].y0 = out[0].vy;
                p->prim[D_800E9628][j][i].x1 = out[3].vx;
                p->prim[D_800E9628][j][i].y1 = out[3].vy;
                quad[0][0] = out[0].vx;
                quad[0][1] = out[0].vy;
                quad[0][2] = out[0].vz;
                quad[3][0] = out[3].vx;
                quad[3][1] = out[3].vy;
                quad[3][2] = out[3].vz;
                if ((d = (s16)scr[i + 1][2] >> 4) > 0) {
                    quad_around_segment(out, scr[i], 5000 / d);
                    p->prim[D_800E9628][j][i].y2 = out[1].vy;
                    p->prim[D_800E9628][j][i].x3 = out[2].vx;
                    p->prim[D_800E9628][j][i].y3 = out[2].vy;
                    p->prim[D_800E9628][j][i].x2 = out[1].vx;
                    quad[1][0] = out[1].vx;
                    quad[1][1] = out[1].vy;
                    quad[1][2] = out[1].vz;
                    quad[2][0] = out[2].vx;
                    quad[2][1] = out[2].vy;
                    quad[2][2] = out[2].vz;
                    if (screen_quad_visible(quad[0]) != 0) {
                        if ((d = ((s16)scr[i][2] + (s16)scr[i + 1][2]) >> 6) >= 0) {
                            addPrim(&ot[d], &p->prim[D_800E9628][j][i]);
                        }
                    }
                }
            }
        }
    }
    fx_timer_tick(&p->timer, mode);
    return 0;
}
