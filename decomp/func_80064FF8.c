/* shotfx_circling_wall_draw - Draws, each frame, the upright animated pieces that sweep in a circle around the player during special-shot kind 10, each changing height and brightness with age, and says when the last one has gone. */
/* INVENTED LINES: this piece compiles to the identical bytes, but some of its lines were written only to steer the compiler.
   The original source surely did not have them.
   Which: The eight lines `otz = 1;` to `otz = 8;` at the top of the function. Nothing reads those values and the compiler throws them away.
   Why: Without them 681 of the 711 words come out identical. gcc 2.95.2 picks the stack places of the values it has to park from the size of an internal table, and that size follows the number of instructions it sees before one of its passes (gcse). The original needs 7 to 10 more instructions there than the natural C gives. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz; } SV3;
typedef struct { u16 a; u8 b; u8 c; } Ent;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0; u8 u0, v0; u16 clut;
    s16 x1, y1; u8 u1, v1; u16 tpage;
    s16 x2, y2; u8 u2, v2; u16 pad1;
    s16 x3, y3; u8 u3, v3; u16 pad2;
} POLY_FT4;
typedef struct {
    u8 attr0, attr1, attr2, attr3;
    s16 x, y;
    u8 w, wpad, h, hpad;
    u16 tpage;
    u8 u, v;
    s16 cx, cy;
    u8 r, g, b, pad;
    s16 mx, my, scalex, scaley;
    s32 rotate;
} SPR;
typedef struct { u16 start; u16 len; s16 ang; s16 step; u16 r; u16 ids[3]; } Tbl;
typedef struct { char pad[0xA]; s16 rot; char pad2[0xC]; s32 x; s32 y; s32 z; char pad3[0xDC]; } Pl;
typedef struct {
    MATRIX *m0;
    MATRIX *m1;
    VECTOR *v;
    s32 uniC;
    void *out;
    MATRIX lm;
    POLY_FT4 poly[2][10];
    Ent ent[10];
    VECTOR pts[11];
    s16 scr[11][3];
    Ent st;
    u8 pl;
} Obj;

typedef struct { unsigned addr : 24; unsigned len : 8; } P_TAG;
#define setaddr(p, _addr) (((P_TAG *)(p))->addr = (u32)(_addr))
#define getaddr(p) (u32)(((P_TAG *)(p))->addr)
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, p)
extern Tbl D_800D4CCC[];
extern Pl D_800F7D28[];
extern s32 D_800E9628;
extern u32 D_800ECE78[][0x800];
extern MATRIX D_800FBE18;
extern s32 D_800F0FA8;
extern u8 D_800D5CC8[][0x14];
extern u16 D_800D4CA8[];
extern u8 D_800D4CC0[];
s32 special_fx_is_frozen(u8);
s32 rcos_v3(s32);
s32 rsin(s32);
void matrix_set_translation(MATRIX *, VECTOR *);
void matrix_compose_gte(MATRIX *, MATRIX *, MATRIX *);
void matrix_position_get(MATRIX *, void *);
void point_project_to_screen(void *, SV3 *, s32);
void fx_sprite_from_def(SPR *, void *, u8);
s32 screen_quad_visible(SV3 *);
void fx_timer_tick(Ent *, u8);
u16 GetTPage(s32, s32, s32, s32);
u16 GetClut(s32, s32);

s32 shotfx_circling_wall_draw(Obj *p, u8 idx, u8 mode)
{
    SPR spr[3];
    VECTOR v[4];
    SV3 q[4];
    Tbl *t;
    Pl *pl;
    u32 *ot;
    s32 ret;
    Ent *e;
    u16 d;
    s32 ang;
    u16 *ids;
    SPR *s;
    s32 i;
    s32 j;
    POLY_FT4 *poly;
    u8 c;
    s32 otz;
    s16 x0, y0, x1, y1, x2, y2, x3, y3;

    otz = 1;
    otz = 2;
    otz = 3;
    otz = 4;
    otz = 5;
    otz = 6;
    otz = 7;
    otz = 8;
    t = &D_800D4CCC[idx];
    pl = &D_800F7D28[p->pl];
    ot = D_800ECE78[D_800E9628];
    if (p->st.a >= t->start + t->len) {
        p->st.c = 1;
    } else if (p->st.a >= t->start) {
        d = p->st.a - t->start;
        if (special_fx_is_frozen(mode) == 0 && p->st.c == 0) {
            if (p->st.b + 1 < 10) {
                p->st.b = p->st.b + 1;
            }
            for (i = p->st.b + 1; i > 0; i--) {
                p->pts[i] = p->pts[i - 1];
            }
            for (i = p->st.b; i > 0; i--) {
                p->ent[i] = p->ent[i - 1];
            }
            ang = ((t->ang + (d + 1) * t->step) << 12) / 360 + pl->rot;
            p->pts[0].vx = (pl->x + t->r * rcos_v3(ang)) >> 12;
            p->pts[0].vy = -pl->z >> 12;
            p->pts[0].vz = (pl->y - t->r * rsin(ang)) >> 12;
            p->ent[0].b = 1;
            p->ent[0].a = 0;
        }
    } else {
        ang = (t->ang << 12) / 360 + pl->rot;
        p->pts[0].vx = (pl->x + t->r * rcos_v3(ang)) >> 12;
        p->pts[0].vy = -pl->z >> 12;
        p->pts[0].vz = (pl->y - t->r * rsin(ang)) >> 12;
        fx_timer_tick(&p->st, mode);
        return 0;
    }
    *p->m1 = D_800FBE18;
    ret = 1;
    for (i = 0; i < 11; i++) {
        *p->v = p->pts[i];
        *p->m0 = p->lm;
        matrix_set_translation(p->m0, p->v);
        matrix_compose_gte(p->m1, p->m0, p->m0);
        matrix_position_get(p->m0, p->out);
        point_project_to_screen(p->out, (SV3 *)p->scr[i], D_800F0FA8);
    }
    ids = t->ids;
    for (i = 0; i < 3; i++) {
        u8 *tex = D_800D5CC8[ids[i]];
        fx_sprite_from_def(&spr[i], tex, mode);
    }
    for (i = 0, e = p->ent; i < p->st.b; i++, e++) {
        if (e->b != 0) {
            ret = 0;
            if (D_800D4CA8[e->a] == 0xFFFF) {
                e->b = 0;
                continue;
            }
            s = &spr[e->a % 3];
            v[0].vx = p->pts[i].vx;
            v[0].vy = p->pts[i].vy - D_800D4CA8[e->a % 10];
            v[0].vz = p->pts[i].vz;
            v[1].vx = p->pts[i + 1].vx;
            v[1].vy = p->pts[i + 1].vy - D_800D4CA8[e->a % 10];
            v[1].vz = p->pts[i + 1].vz;
            for (j = 0; j < 2; j++) {
                *p->v = v[j];
                *p->m0 = p->lm;
                matrix_set_translation(p->m0, p->v);
                matrix_compose_gte(p->m1, p->m0, p->m0);
                matrix_position_get(p->m0, p->out);
                point_project_to_screen(p->out, &q[j], D_800F0FA8);
            }
            q[2].vx = p->scr[i][0];
            q[2].vy = p->scr[i][1];
            q[2].vz = p->scr[i][2];
            q[3].vx = p->scr[i + 1][0];
            q[3].vy = p->scr[i + 1][1];
            q[3].vz = p->scr[i + 1][2];
            if (screen_quad_visible(q) != 0) {
                p->poly[D_800E9628][i].r0 = p->poly[D_800E9628][i].g0 = p->poly[D_800E9628][i].b0 = D_800D4CC0[e->a % 10];
                c = s->u;
                p->poly[D_800E9628][i].u0 = p->poly[D_800E9628][i].u2 = c;
                p->poly[D_800E9628][i].u1 = p->poly[D_800E9628][i].u3 = c + s->w - 1;
                c = s->v;
                p->poly[D_800E9628][i].v0 = p->poly[D_800E9628][i].v1 = c;
                p->poly[D_800E9628][i].v2 = p->poly[D_800E9628][i].v3 = c + s->h - 1;
                if (mode == 1) {
                    p->poly[D_800E9628][i].tpage = GetTPage(s->attr3 & 3, 1, 0x300, 0x100);
                    p->poly[D_800E9628][i].clut = GetClut(s->cx, s->cy);
                } else {
                    p->poly[D_800E9628][i].tpage = GetTPage(s->attr3 & 3, 1, 0x340, 0x100);
                    p->poly[D_800E9628][i].clut = GetClut(s->cx, s->cy);
                }
                p->poly[D_800E9628][i].x0 = q[0].vx;
                p->poly[D_800E9628][i].y0 = q[0].vy;
                p->poly[D_800E9628][i].x1 = q[1].vx;
                p->poly[D_800E9628][i].y1 = q[1].vy;
                p->poly[D_800E9628][i].x2 = q[2].vx;
                p->poly[D_800E9628][i].y2 = q[2].vy;
                p->poly[D_800E9628][i].x3 = q[3].vx;
                p->poly[D_800E9628][i].y3 = q[3].vy;
                otz = ((q[2].vz + q[3].vz) >> 6) - 1;
                if (otz >= 0) {
                    addPrim(&ot[otz], &p->poly[D_800E9628][i]);
                }
            }
            fx_timer_tick(e, mode);
        }
    }
    if (ret != 0) {
        return 1;
    }
    fx_timer_tick(&p->st, mode);
    return 0;
}
