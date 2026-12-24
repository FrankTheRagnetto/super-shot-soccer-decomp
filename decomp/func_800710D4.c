/* fx_ground_streak_draw - Draws, each frame, a streak on the grass under the path of the special shot's ball, wider when the ball is low, which then shortens and disappears; used by kinds 0, 7 and 18. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s16 vx, vy, vz; } SXYZ;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0; u16 clut;
    s16 x1, y1;
    u8 u1, v1; u16 tpage;
    s16 x2, y2;
    u8 u2, v2; u16 pad1;
    s16 x3, y3;
    u8 u3, v3; u16 pad2;
} POLY_FT4;

typedef struct {
    POLY_FT4 p[2][2];
    u16 age;
} Elem;

typedef struct {
    MATRIX *m0;
    MATRIX *m1;
    MATRIX *m2;
    VECTOR *vec;
    SVECTOR *sv;
    MATRIX *m5;
    MATRIX mat;
    Elem e[30];
    SXYZ hist[31][3];
    u16 cnt;
    u8 done;
    u8 n;
} Trail;

typedef struct { unsigned addr : 24; unsigned len : 8; } P_TAG;
#define setaddr(p, _addr) (((P_TAG *)(p))->addr = (u32)(_addr))
#define getaddr(p) (u32)(((P_TAG *)(p))->addr)
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, p)

typedef struct { u16 a, b, c; u16 v3, v4; s16 y; u8 flip; u8 padD; } TrailDef;

typedef struct { u8 pad[0x18]; s32 x, y, z; } Ball;

extern TrailDef D_800D5664[];
extern s32 D_800E9628;
extern u8 D_800ECE78[][0x2000];
extern Ball D_800F9428;
extern MATRIX D_800FBE18;
extern s32 D_800F0FA8;

void fx_timer_tick();
int special_fx_is_frozen();
void quad_around_segment(SVECTOR *, s16 *, u16);
int screen_quad_visible();
void matrix_set_translation();
void matrix_compose_gte();
void matrix_position_get();
void point_project_to_screen();

s32 fx_ground_streak_draw(Trail *p, u8 kind, u8 speed)
{
    VECTOR v0;
    SVECTOR c[4];
    VECTOR v;
    s16 out[6][3];
    VECTOR v2;
    SVECTOR sv;
    TrailDef *def;
    Elem *e;
    u32 *ot;
    Ball *ball;
    s32 i;
    s32 j;
    s32 ok;
    u16 t;
    s32 m;
    s32 z;

    def = &D_800D5664[kind];
    ball = &D_800F9428;
    ot = (u32 *)D_800ECE78[D_800E9628];
    if (p->cnt >= def->a + def->b) {
        p->done = 1;
    } else if (p->cnt >= def->a) {
        t = p->cnt - def->a;
        if (t == 0) {
            p->hist[0][0].vx = ball->x >> 12;
            p->hist[0][0].vy = -ball->z >> 12;
            p->hist[0][0].vz = ball->y >> 12;
            fx_timer_tick(&p->cnt, speed);
            return 0;
        }
        if (special_fx_is_frozen(speed) == 0) {
            if (p->done == 0) {
                if (p->n + 1 < 30) {
                    p->n++;
                    for (i = p->n; i > 0; i--) {
                        for (j = 0; j < 3; j++) {
                            p->hist[i][j].vx = p->hist[i - 1][j].vx;
                            p->hist[i][j].vy = p->hist[i - 1][j].vy;
                            p->hist[i][j].vz = p->hist[i - 1][j].vz;
                        }
                    }
                    p->hist[0][0].vx = ball->x >> 12;
                    p->hist[0][0].vy = -ball->z >> 12;
                    p->hist[0][0].vz = ball->y >> 12;
                    out[0][0] = p->hist[0][0].vx;
                    out[0][1] = p->hist[0][0].vz;
                    out[0][2] = -p->hist[0][0].vy;
                    out[1][0] = p->hist[1][0].vx;
                    out[1][1] = p->hist[1][0].vz;
                    out[1][2] = -p->hist[0][0].vy;
                    if (def->y + p->hist[0][0].vy > 30) {
                        quad_around_segment(c, out[0], def->y + p->hist[0][0].vy);
                    } else {
                        quad_around_segment(c, out[0], 0);
                    }
                    if (p->n == 1) {
                        p->hist[0][1].vx = c[3].vx;
                        p->hist[0][1].vz = c[3].vy;
                        p->hist[0][2].vx = c[0].vx;
                        p->hist[0][2].vz = c[0].vy;
                        p->hist[1][1].vx = c[2].vx;
                        p->hist[1][1].vz = c[2].vy;
                        p->hist[1][2].vx = c[1].vx;
                        p->hist[1][2].vz = c[1].vy;
                    } else {
                        p->hist[0][1].vx = c[3].vx;
                        p->hist[0][1].vz = c[3].vy;
                        p->hist[0][2].vx = c[0].vx;
                        p->hist[0][2].vz = c[0].vy;
                    }
                }
            } else if (p->n != 0) {
                p->n--;
            } else {
                return 1;
            }
        }
    } else {
        fx_timer_tick(&p->cnt, speed);
        return 0;
    }
    *p->m1 = D_800FBE18;
    e = p->e;
    if (p->n != 0) {
        for (i = 0; i < 3; i++) {
            *p->m0 = p->mat;
            p->vec->vx = p->hist[0][i].vx;
            p->vec->vy = 0;
            if (i == 0) {
                p->vec->vy = (def->y + p->hist[0][0].vy) / 8;
                if (def->flip != 0) {
                    p->vec->vy = -(p->vec->vy * 4);
                }
            }
            p->vec->vz = p->hist[0][i].vz;
            matrix_set_translation(p->m0, p->vec);
            matrix_compose_gte(p->m1, p->m0, p->m0);
            matrix_position_get(p->m0, p->m5);
            point_project_to_screen(p->m5, out[i], D_800F0FA8);
        }
    }
    for (i = 0, e = p->e; i < p->n; i++, e++) {
        ok = 1;
        for (j = 0; j < 3; j++) {
            *p->m0 = p->mat;
            p->vec->vx = p->hist[i + 1][j].vx;
            p->vec->vy = 0;
            if (j == 0) {
                p->vec->vy = (def->y + p->hist[i + 1][0].vy) / 8;
                if (def->flip != 0) {
                    p->vec->vy = -(p->vec->vy * 4);
                } else if (p->hist[i + 1][0].vy < -250) {
                    ok = 0;
                }
            }
            p->vec->vz = p->hist[i + 1][j].vz;
            matrix_set_translation(p->m0, p->vec);
            matrix_compose_gte(p->m1, p->m0, p->m0);
            matrix_position_get(p->m0, p->m5);
            point_project_to_screen(p->m5, out[j + 3], D_800F0FA8);
        }
        if (ok) {
            for (m = 0; m < 2; m++) {
                e->p[D_800E9628][m].x0 = out[0][0];
                e->p[D_800E9628][m].y0 = out[0][1];
                e->p[D_800E9628][m].x1 = out[m + 1][0];
                e->p[D_800E9628][m].y1 = out[m + 1][1];
                e->p[D_800E9628][m].x2 = out[3][0];
                e->p[D_800E9628][m].y2 = out[3][1];
                e->p[D_800E9628][m].x3 = out[m + 4][0];
                e->p[D_800E9628][m].y3 = out[m + 4][1];
                e->p[D_800E9628][m].r0 = e->p[D_800E9628][m].g0 = e->p[D_800E9628][m].b0 = 0x80;
                if (screen_quad_visible(out)) {
                    z = (out[m][2] + out[m + 1][2] + out[m + 3][2] + out[m + 4][2]) >> 7;
                    if (z > 0) {
                        addPrim(&ot[z], &e->p[D_800E9628][m]);
                    }
                }
            }
        }
        for (j = 0; j < 3; j++) {
            out[0][j] = out[3][j];
            out[1][j] = out[4][j];
            out[2][j] = out[5][j];
        }
        fx_timer_tick(&e->age, speed);
        if (e->age >= def->c) {
            e->age = 0;
            p->n--;
        }
    }
    fx_timer_tick(&p->cnt, speed);
    return 0;
}
