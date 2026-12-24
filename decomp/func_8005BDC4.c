/* shotfx_ground_ring_draw - Draws, each frame, the flat ring that spreads out on the pitch from the spot where the player stood, fading as it grows, and says when it is finished. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { u32 addr : 24; u32 len : 8; u8 r0, g0, b0, code; } P_TAG;
typedef struct {
    u32 addr : 24; u32 len : 8; u8 r0, g0, b0, code;
    s16 x0, y0; u8 u0, v0; u16 clut;
    s16 x1, y1; u8 u1, v1; u16 tpage;
    s16 x2, y2; u8 u2, v2; u16 pad1;
    s16 x3, y3; u8 u3, v3; u16 pad2;
} POLY_FT4;
typedef struct {
    MATRIX *m;
    s32 *pos;
    POLY_FT4 poly[2][16];
    s32 r;
    VECTOR c;
    u16 timer;
    u8 obj;
} W;
typedef struct { u16 a, len; s32 acc; s32 speed; u16 width; u16 frame; } E;
typedef struct { u8 pad0[0x18]; s32 x, y, z; u8 pad24[0xDC]; } Obj;
extern E D_800D4280[];
extern Obj D_800F7D28[];
extern s32 D_800E9628;
extern u32 D_800ECE78[][0x800];
extern s32 D_800F0FA8;
extern MATRIX D_800FBE18;
void fx_timer_tick(u16 *, u8);
s32 fixed_mul(s32, s32);
s32 screen_quad_visible(u16 *);
s32 rcos_v3(s32);
s32 rsin(s32);
int memset();
void matrix_set_translation();
void matrix_compose_gte();
void matrix_position_get();
void point_project_to_screen();

s32 shotfx_ground_ring_draw(W *w, u8 id, u8 arg2)
{
    s16 pts[4][3];
    s16 scr[4][3];
    s32 pad[4];
    s32 r[2];
    VECTOR out;
    E *e;
    Obj *o;
    u32 *ot;
    s32 i;
    s32 j;
    s32 z;
    s16 ang;

    e = &D_800D4280[id];
    o = &D_800F7D28[w->obj];
    ot = D_800ECE78[D_800E9628];
    if (w->timer >= e->a + e->len) {
        return 1;
    }
    if (w->timer <= e->a) {
        if (w->timer == e->a) {
            w->c.vx = o->x >> 12;
            w->c.vy = -o->z >> 12;
            w->c.vz = o->y >> 12;
        } else {
            fx_timer_tick(&w->timer, arg2);
            return 0;
        }
    }
    if (e->acc * (w->timer - e->a) + e->speed >= 0) {
        w->r = (fixed_mul(0x800, e->acc) * (w->timer - e->a) + e->speed) * (w->timer - e->a);
    }
    r[0] = w->r >> 12;
    r[0] = w->r >> 12;
    r[0] = w->r >> 12;
    r[1] = r[0] + e->width;
    pts[0][0] = w->c.vx + (r[0] * rcos_v3(0) >> 12);
    pts[0][1] = 0;
    pts[0][2] = w->c.vz - (r[0] * rsin(0) >> 12);
    pts[1][0] = w->c.vx + (r[1] * rcos_v3(0) >> 12);
    pts[1][1] = 0;
    pts[1][2] = w->c.vz - (r[1] * rsin(0) >> 12);
    for (j = 0; j < 2; j++) {
        w->pos[0] = pts[j][0];
        w->pos[1] = pts[j][1];
        w->pos[2] = pts[j][2];
        memset(w->m, 0, 0x20);
        w->m->m[0][0] = w->m->m[1][1] = w->m->m[2][2] = 0x1000;
        matrix_set_translation(w->m, w->pos);
        matrix_compose_gte(&D_800FBE18, w->m, w->m);
        matrix_position_get(w->m, &out);
        point_project_to_screen(&out, scr[j], D_800F0FA8);
    }
    for (i = 0; i < 16; i++) {
        ang = (i + 1) * 256;
        ang = ang % 4096;
        pts[2][0] = w->c.vx + (r[0] * rcos_v3(ang) >> 12);
        pts[2][1] = 0;
        pts[2][2] = w->c.vz - (r[0] * rsin(ang) >> 12);
        pts[3][0] = w->c.vx + (r[1] * rcos_v3(ang) >> 12);
        pts[3][1] = 0;
        pts[3][2] = w->c.vz - (r[1] * rsin(ang) >> 12);
        for (j = 2; j < 4; j++) {
            w->pos[0] = pts[j][0];
            w->pos[1] = pts[j][1];
            w->pos[2] = pts[j][2];
            memset(w->m, 0, 0x20);
            w->m->m[0][0] = w->m->m[1][1] = w->m->m[2][2] = 0x1000;
            matrix_set_translation(w->m, w->pos);
            matrix_compose_gte(&D_800FBE18, w->m, w->m);
            matrix_position_get(w->m, &out);
            point_project_to_screen(&out, scr[j], D_800F0FA8);
        }
        if (screen_quad_visible((u16 *)scr)) {
            z = (scr[0][2] + scr[1][2] + scr[2][2] + scr[3][2]) >> 6;
            if (z >= 0) {
                w->poly[D_800E9628][i].r0 = w->poly[D_800E9628][i].g0 = w->poly[D_800E9628][i].b0 =
                    (e->len - (w->timer - e->a)) * 128 / e->len;
                w->poly[D_800E9628][i].x0 = scr[0][0];
                w->poly[D_800E9628][i].y0 = scr[0][1];
                w->poly[D_800E9628][i].x1 = scr[1][0];
                w->poly[D_800E9628][i].y1 = scr[1][1];
                w->poly[D_800E9628][i].x2 = scr[2][0];
                w->poly[D_800E9628][i].y2 = scr[2][1];
                w->poly[D_800E9628][i].x3 = scr[3][0];
                w->poly[D_800E9628][i].y3 = scr[3][1];
                ((P_TAG *)&w->poly[D_800E9628][i])->addr = ((P_TAG *)&ot[z])->addr;
                ((P_TAG *)&ot[z])->addr = (u32)&w->poly[D_800E9628][i];
            }
        }
        for (j = 0; j < 3; j++) {
            scr[0][j] = scr[2][j];
            scr[1][j] = scr[3][j];
        }
    }
    fx_timer_tick(&w->timer, arg2);
    return 0;
}
