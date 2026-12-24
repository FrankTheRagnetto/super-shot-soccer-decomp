/* shotfx_ball_ribbon_draw - Draws, each frame, the smooth ribbon streaming behind the ball during some special shots, then shortens it to nothing and says when it is gone. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s16 x, y, z; } Scr;
typedef struct { u32 addr : 24; u32 len : 8; u8 r0, g0, b0, code; } P_TAG;
typedef struct {
    u32 addr : 24; u32 len : 8; u8 r0, g0, b0, code;
    s16 x0, y0; u8 u0, v0; u16 clut;
    s16 x1, y1; u8 u1, v1; u16 tpage;
    s16 x2, y2; u8 u2, v2; u16 pad1;
    s16 x3, y3; u8 u3, v3; u16 pad2;
} POLY_FT4;
typedef struct {
    MATRIX *m0;
    MATRIX *m1;
    s32 pts[30][3];
    Scr scr[30];
    POLY_FT4 poly[2][29];
    u16 cnt;
    u8 end;
    u8 n;
} W;
typedef struct { u16 a, len; u8 b4, b5, n, b7, b8, b9, flat, bB; } E;
typedef struct { u8 pad0[0x18]; s32 pos[3]; u8 pad24[0xDC]; } Obj;
extern E D_800D41FC[];
extern Obj D_800F7D28[];
extern s32 D_800E9628;
extern u32 D_800ECE78[][0x800];
extern s32 D_800F0FA8;
extern MATRIX D_800FBE18;
void fx_timer_tick(u16 *, u8);
s32 special_fx_is_frozen(u8);
void fx_ribbon_edge_points(SVECTOR *, Scr *, s32);
s32 screen_quad_visible(u16 *);
void memset();
void matrix_set_translation();
void matrix_compose_gte();
void matrix_position_get();
void point_project_to_screen();

s32 shotfx_ball_ribbon_draw(W *w, u8 id, u8 arg2)
{
    VECTOR out;
    s32 v[3];
    Scr q[4];
    SVECTOR a[2];
    SVECTOR b[2];
    SVECTOR c[2];
    E *e;
    Obj *ball;
    u32 *ot;
    s32 i;
    s32 z;

    ball = &D_800F7D28[23];
    e = &D_800D41FC[id];
    ot = D_800ECE78[D_800E9628];
    if (w->cnt >= e->a + e->len) {
        w->end = 1;
    } else if (w->cnt < e->a) {
        fx_timer_tick(&w->cnt, arg2);
        return 0;
    }
    fx_timer_tick(&w->cnt, arg2);
    if (special_fx_is_frozen(arg2) == 0) {
        if (w->end == 0) {
            if (w->n < e->n - 1) {
                w->n++;
            }
            for (i = w->n; i > 0; i--) {
                w->pts[i][0] = w->pts[i - 1][0];
                w->pts[i][1] = w->pts[i - 1][1];
                w->pts[i][2] = w->pts[i - 1][2];
            }
            for (i = 0; i < 3; i++) {
                w->pts[0][i] = ball->pos[i];
            }
        } else {
            if (w->n == 0 || --w->n == 0) {
                return 1;
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            w->pts[0][i] = ball->pos[i];
        }
    }
    memset(w->m0, 0, 0x20);
    for (i = 0; i < 3; i++) {
        w->m0->m[i][i] = 0x1000;
    }
    for (i = 0; i < w->n - 1; i++) {
        v[0] = w->pts[i][0] >> 12;
        if (e->flat) {
            v[1] = -15;
        } else {
            v[1] = (-w->pts[i][2] >> 12) - 15;
        }
        v[2] = w->pts[i][1] >> 12;
        matrix_set_translation(w->m0, v);
        matrix_compose_gte(&D_800FBE18, w->m0, w->m1);
        matrix_position_get(w->m1, &out);
        point_project_to_screen(&out, &w->scr[i], D_800F0FA8);
    }
    for (i = 0; i < w->n - 3; i++) {
        if (w->scr[i].z == 0) {
            continue;
        }
        if (i == 0) {
            fx_ribbon_edge_points(c, &w->scr[0], D_800F0FA8 * 15 / w->scr[0].z);
            a[0] = c[0];
            a[1] = c[1];
        } else {
            fx_ribbon_edge_points(c, &w->scr[i], D_800F0FA8 * 15 / w->scr[i].z);
            b[0] = c[0];
            b[1] = c[1];
            q[0].x = a[0].vx;
            q[0].y = a[0].vy;
            q[0].z = a[0].vz;
            q[1].x = a[1].vx;
            q[1].y = a[1].vy;
            q[1].z = a[1].vz;
            q[2].x = b[0].vx;
            q[2].y = b[0].vy;
            q[2].z = b[0].vz;
            q[3].x = b[1].vx;
            q[3].y = b[1].vy;
            q[3].z = b[1].vz;
            if (screen_quad_visible((u16 *)q)) {
                w->poly[D_800E9628][i].x0 = a[0].vx;
                w->poly[D_800E9628][i].y0 = a[0].vy;
                w->poly[D_800E9628][i].x1 = a[1].vx;
                w->poly[D_800E9628][i].y1 = a[1].vy;
                w->poly[D_800E9628][i].x2 = b[0].vx;
                w->poly[D_800E9628][i].y2 = b[0].vy;
                w->poly[D_800E9628][i].x3 = b[1].vx;
                w->poly[D_800E9628][i].y3 = b[1].vy;
                z = (w->scr[i].z + w->scr[i + 1].z) >> 6;
                if (z > 0) {
                    ((P_TAG *)&w->poly[D_800E9628][i])->addr = ((P_TAG *)&ot[z])->addr;
                    ((P_TAG *)&ot[z])->addr = (u32)&w->poly[D_800E9628][i];
                }
            }
            a[0] = b[0];
            a[1] = b[1];
        }
    }
    return 0;
}
