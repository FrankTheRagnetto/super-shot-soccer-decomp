/* fx18_wake_draw - Draws, each frame, two jagged strips that open out like a wake on the left and right of the path of the curling special shot (kind 18), getting wider and taller the older they are. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { u32 addr : 24; u32 len : 8; u8 r0, g0, b0, code; } P_TAG;
typedef struct {
    u32 addr : 24; u32 len : 8;
    u8 r0, g0, b0, code;
    s16 x0, y0; u8 u0, v0; u16 clut;
    s16 x1, y1; u8 u1, v1; u16 tpage;
    s16 x2, y2; u8 u2, v2; u16 pad1;
    s16 x3, y3; u8 u3, v3; u16 pad2;
} POLY_FT4;
typedef struct { u8 pad0[0x18]; s32 x; s32 y; s32 z; u8 pad24[0x100 - 0x24]; } Obj;
typedef struct { u16 start; u16 len; u16 a; u16 b; u8 rnd; u8 pad9; u16 frame; u8 useObj; u8 padD; } Ent;
typedef struct {
    MATRIX *m0;             /* 0x00 */
    MATRIX *m4;
    void *unk8;
    VECTOR *v;              /* 0x0C */
    void *unk10;
    MATRIX *m14;            /* 0x14 */
    POLY_FT4 poly[2][2][10]; /* 0x18 */
    MATRIX mat;             /* 0x658 */
    s16 tr[73][3];          /* 0x678 */
    u16 cnt;                /* 0x82E */
    u8 stop;                /* 0x830 */
    u8 n;                   /* 0x831 */
    u8 who;                 /* 0x832 */
} Work;
extern Ent D_800D5224[];
extern Obj D_800F7D28[];
extern Obj D_800F9428;
extern MATRIX D_800FBE18;
extern s32 D_800F0FA8;
extern s32 D_800E9628;
extern u32 D_800ECE78[][0x800];
s32 rand_byte();
s32 special_fx_is_frozen();
s32 screen_quad_visible();
void quad_across_segment_end();
void fx_timer_tick();
void matrix_set_translation();
void matrix_compose_gte();
void matrix_position_get();
void point_project_to_screen();
#define addPrim(ot, p) \
    ((P_TAG *)(p))->addr = ((P_TAG *)(ot))->addr, ((P_TAG *)(ot))->addr = (u32)(p)

s32 fx18_wake_draw(Work *arg0, u8 arg1, u8 arg2) {
    s16 quad[4][4];
    s16 pts[5][11][3];
    s16 scr[4][3];
    Ent *e;
    Obj *o;
    u32 *ot;
    u16 a, b;
    s32 i, j, k;
    s32 z;

    e = &D_800D5224[arg1];
    if (e->useObj != 0) {
        o = &D_800F7D28[arg0->who];
    } else {
        o = &D_800F9428;
    }
    ot = D_800ECE78[D_800E9628];
    if (arg0->cnt >= e->start + e->len) {
        return 1;
    }
    if (arg0->cnt < e->start) {
        fx_timer_tick(&arg0->cnt, arg2);
        return 0;
    }
    if (special_fx_is_frozen(arg2) == 0 && arg0->stop == 0) {
        s32 t = arg0->n + 1;
        if (t < 0x3E) {
            arg0->n = t;
        }
        for (i = arg0->n - 1; i > 0; i--) {
            arg0->tr[i][0] = arg0->tr[i - 1][0];
            arg0->tr[i][1] = arg0->tr[i - 1][1];
            arg0->tr[i][2] = arg0->tr[i - 1][2];
        }
        arg0->tr[0][0] = o->x >> 12;
        arg0->tr[0][1] = o->y >> 12;
        arg0->tr[0][2] = o->z >> 12;
    }
    a = e->a;
    b = e->b;
    for (i = 0; i < arg0->n / 6; i++) {
        quad_across_segment_end(quad, arg0->tr[i * 6], a, (u16)(a + b));
        for (k = 0; k < 4; k++) {
            pts[k][i][0] = quad[k][0];
            pts[k][i][1] = quad[k][1];
            pts[k][i][2] = quad[k][2];
            if (k == 1 || k == 3) {
                if (special_fx_is_frozen(arg2) == 0 && i != 0) {
                    pts[k][i][0] += rand_byte() % (e->rnd * 2) - e->rnd;
                    pts[k][i][1] += rand_byte() % (e->rnd * 2) - e->rnd;
                    pts[k][i][2] = b + rand_byte() % (e->rnd * 2) - e->rnd;
                } else {
                    pts[k][i][2] = b;
                }
            } else {
                pts[k][i][2] = 0;
                pts[k][i][2] = 0;
                pts[k][i][2] = 0;
                pts[k][i][2] = 0;
            }
        }
        a += e->a;
        b += e->b;
    }
    *arg0->m4 = D_800FBE18;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            arg0->v->vx = pts[i * 2 + j][0][0];
            arg0->v->vy = -pts[i * 2 + j][0][2];
            arg0->v->vz = pts[i * 2 + j][0][1];
            *arg0->m0 = arg0->mat;
            matrix_set_translation(arg0->m0, arg0->v);
            matrix_compose_gte(arg0->m4, arg0->m0, arg0->m0);
            matrix_position_get(arg0->m0, arg0->m14);
            point_project_to_screen(arg0->m14, scr[j], D_800F0FA8);
        }
        for (k = 0; k < arg0->n / 6 - 1; k++) {
            for (j = 0; j < 2; j++) {
                arg0->v->vx = pts[i * 2 + j][k + 1][0];
                arg0->v->vy = -pts[i * 2 + j][k + 1][2];
                arg0->v->vz = pts[i * 2 + j][k + 1][1];
                *arg0->m0 = arg0->mat;
                matrix_set_translation(arg0->m0, arg0->v);
                matrix_compose_gte(arg0->m4, arg0->m0, arg0->m0);
                matrix_position_get(arg0->m0, arg0->m14);
                point_project_to_screen(arg0->m14, scr[j + 2], D_800F0FA8);
            }
            if (screen_quad_visible(scr) != 0) {
                arg0->poly[D_800E9628][i][k].x0 = scr[0][0];
                arg0->poly[D_800E9628][i][k].y0 = scr[0][1];
                arg0->poly[D_800E9628][i][k].x1 = scr[1][0];
                arg0->poly[D_800E9628][i][k].y1 = scr[1][1];
                arg0->poly[D_800E9628][i][k].x2 = scr[2][0];
                arg0->poly[D_800E9628][i][k].y2 = scr[2][1];
                arg0->poly[D_800E9628][i][k].x3 = scr[3][0];
                arg0->poly[D_800E9628][i][k].y3 = scr[3][1];
                z = (scr[0][2] + scr[1][2] + scr[2][2] + scr[3][2]) >> 7;
                if (z > 0) {
                    addPrim(&ot[z], &arg0->poly[D_800E9628][i][k]);
                }
            }
            for (j = 0; j < 3; j++) {
                scr[0][j] = scr[2][j];
                scr[1][j] = scr[3][j];
            }
        }
    }
    fx_timer_tick(&arg0->cnt, arg2);
    return 0;
}
