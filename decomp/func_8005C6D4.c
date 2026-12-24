/* bounce_shot_burst_draw - Draws, each frame, the turning rings that spread out on the ground at each spot where the bouncing special shot (kind 6) hits the pitch. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;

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
    POLY_FT4 poly[2][8];
    s32 r;
    s16 pos[3];
    u16 age;
    u8 flag;
    u8 pad28D[3];
} Ring;

typedef struct {
    MATRIX *m0;
    MATRIX *m1;
    VECTOR *vec;
    MATRIX *m3;
    MATRIX mat;
    Ring e[3];
    s16 pos[3];
    u16 cnt;
} Work;

typedef struct { unsigned addr : 24; unsigned len : 8; } P_TAG;
#define setaddr(p, _addr) (((P_TAG *)(p))->addr = (u32)(_addr))
#define getaddr(p) (u32)(((P_TAG *)(p))->addr)
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, p)

typedef struct { u16 delay; u16 life[3]; s32 acc[3]; s32 vel[3]; u16 width[3]; u16 frame; } RingDef;

typedef struct { u8 pad[0x18]; s32 x, y, z; } Ball;

extern RingDef D_800D4410[];
extern s32 D_800E9628;
extern u8 D_800ECE78[][0x2000];
extern Ball D_800F9428;
extern u8 D_800FC41C[];
extern MATRIX D_800FBE18;
extern s32 D_800F0FA8;

void fx_timer_tick();
int special_fx_is_frozen();
int screen_quad_visible();
s32 fixed_mul(s32, s32);
int rcos_v3();
int rsin();
void matrix_set_translation();
void matrix_compose_gte();
void matrix_position_get();
void point_project_to_screen();

s32 bounce_shot_burst_draw(Work *p, u8 kind, u8 speed)
{
    s32 r[2];
    s16 pts[4][3];
    s16 out[4][3];
    RingDef *def;
    u32 *ot;
    s32 i;
    u16 t;
    Ring *e;
    s32 j;
    s32 k;
    s32 z;
    s16 ang;
    Ball *ball;

    def = &D_800D4410[kind];
    ball = &D_800F9428;
    ot = (u32 *)D_800ECE78[D_800E9628];
    if (p->cnt < def->delay) {
        p->pos[0] = ball->x >> 12;
        p->pos[1] = -ball->z >> 12;
        p->pos[2] = ball->y >> 12;
        fx_timer_tick(&p->cnt, speed);
        return 0;
    }
    t = p->cnt - def->delay;
    if (special_fx_is_frozen(speed) == 0) {
        for (i = 0, e = p->e; i < 3; i++, e++) {
            if (e->flag == 0 && D_800FC41C[i] != 0) {
                e->flag = 1;
                for (j = 0; j < 3; j++) {
                    e->pos[j] = p->pos[j];
                }
                e->age = 0;
                D_800FC41C[i] = 0;
            }
        }
    }
    *p->m1 = D_800FBE18;
    for (i = 0, e = p->e; i < 3; i++, e++) {
        if (e->flag != 0) {
            if (def->acc[i] * e->age + def->vel[i] >= 0) {
                e->r = (fixed_mul(0x800, def->acc[i]) * e->age + def->vel[i]) * e->age;
            }
            r[0] = e->r >> 12;
            r[1] = r[0] + def->width[i];
            ang = t * 2048 / 18;
            pts[0][0] = e->pos[0] + ((r[0] * rcos_v3(ang)) >> 12);
            pts[0][1] = 0;
            pts[0][2] = e->pos[2] - ((r[0] * rsin(ang)) >> 12);
            pts[1][0] = e->pos[0] + ((r[1] * rcos_v3(ang)) >> 12);
            pts[1][1] = 0;
            pts[1][2] = e->pos[2] - ((r[1] * rsin(ang)) >> 12);
            for (j = 0; j < 2; j++) {
                p->vec->vx = pts[j][0];
                p->vec->vy = pts[j][1];
                p->vec->vz = pts[j][2];
                *p->m0 = p->mat;
                matrix_set_translation(p->m0, p->vec);
                matrix_compose_gte(p->m1, p->m0, p->m0);
                matrix_position_get(p->m0, p->m3);
                point_project_to_screen(p->m3, out[j], D_800F0FA8);
            }
            for (k = 0; k < 8; k++) {
                ang = (k + 1) * 512 + t * 2048 / 18;
                ang = ang % 4096;
                pts[2][0] = e->pos[0] + ((r[0] * rcos_v3(ang)) >> 12);
                pts[2][1] = 0;
                pts[2][2] = e->pos[2] - ((r[0] * rsin(ang)) >> 12);
                pts[3][0] = e->pos[0] + ((r[1] * rcos_v3(ang)) >> 12);
                pts[3][1] = 0;
                pts[3][2] = e->pos[2] - ((r[1] * rsin(ang)) >> 12);
                for (j = 2; j < 4; j++) {
                    p->vec->vx = pts[j][0];
                    p->vec->vy = pts[j][1];
                    p->vec->vz = pts[j][2];
                    *p->m0 = p->mat;
                    matrix_set_translation(p->m0, p->vec);
                    matrix_compose_gte(p->m1, p->m0, p->m0);
                    matrix_position_get(p->m0, p->m3);
                    point_project_to_screen(p->m3, out[j], D_800F0FA8);
                }
                if (screen_quad_visible(out)) {
                    z = (out[0][2] + out[1][2] + out[2][2] + out[3][2]) >> 6;
                    if (z >= 0) {
                        e->poly[D_800E9628][k].r0 = e->poly[D_800E9628][k].g0 = e->poly[D_800E9628][k].b0 = (def->life[i] - e->age) * 128 / def->life[i];
                        e->poly[D_800E9628][k].x0 = out[0][0];
                        e->poly[D_800E9628][k].y0 = out[0][1];
                        e->poly[D_800E9628][k].x1 = out[1][0];
                        e->poly[D_800E9628][k].y1 = out[1][1];
                        e->poly[D_800E9628][k].x2 = out[2][0];
                        e->poly[D_800E9628][k].y2 = out[2][1];
                        e->poly[D_800E9628][k].x3 = out[3][0];
                        e->poly[D_800E9628][k].y3 = out[3][1];
                        addPrim(&ot[z], &e->poly[D_800E9628][k]);
                    }
                }
                for (j = 0; j < 3; j++) {
                    out[0][j] = out[2][j];
                    out[1][j] = out[3][j];
                }
            }
            fx_timer_tick(&e->age, speed);
            if (def->life[i] <= e->age) {
                e->flag = 0;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        p->pos[0] = ball->x >> 12;
        p->pos[1] = -ball->z >> 12;
        p->pos[2] = ball->y >> 12;
    }
    fx_timer_tick(&p->cnt, speed);
    return 0;
}
