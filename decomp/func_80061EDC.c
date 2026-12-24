/* fx_ball_model_tumble_draw - Draws, each frame, the 3D piece of special-shot effect kind 1 that sits on the ball, tumbling over and growing from a start size, and says when it has finished. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { u8 pad[0x18]; s32 x; s32 y; s32 z; } Ball;
typedef struct { u8 pad[0xA]; s16 unk0A; u8 pad2[0x18 - 0xC]; s32 x; s32 y; s32 z; u8 pad3[0x100 - 0x24]; } Obj;
typedef struct { MATRIX *m0; MATRIX *m1; u16 cnt; u8 who; } Thing;
typedef struct { u16 start; u16 len; s16 base; u16 pad; s32 rate; u8 idx; } Ent10;
typedef struct { s32 a; s32 b; s32 c; s32 d[3]; } Ent18;

extern Ent10 D_800D49FC[];
extern Ent18 D_800EC480[];
extern Ent18 D_800EC4F8[];
extern s32 D_800E9628;
extern u8 D_800ECE78[];
extern MATRIX D_800FBE18;
extern Obj D_800F7D28[];

int matrix_set_translation();
int RotMatrixYXZ_gte();
int memset();
int matrix_compose_gte();
int gte_set_matrix();
int model_draw_all();
int fx_timer_tick();

s32 fx_ball_model_tumble_draw(Thing *p, u8 arg1, u8 arg2) {
    Ent10 *e;
    Ent18 *t;
    Obj *o;
    u8 *buf;
    VECTOR v;
    SVECTOR r;
    s32 i;
    Obj *b;

    e = &D_800D49FC[arg1];
    b = &D_800F7D28[23];
    o = &D_800F7D28[p->who];
    buf = D_800ECE78 + (D_800E9628 << 13);
    if (arg2 == 1) {
        t = &D_800EC480[e->idx];
    } else {
        t = &D_800EC4F8[e->idx];
    }
    if (p->cnt >= e->start + e->len) {
        return 1;
    }
    if (p->cnt < e->start) {
        fx_timer_tick(&p->cnt, arg2);
        return 0;
    }
    r.vz = 0;
    v.vx = b->x >> 12;
    v.vy = -b->z >> 12;
    v.vz = b->y >> 12;
    r.vx = p->cnt << 8;
    r.vy = o->unk0A;
    memset(p->m1, 0, 0x20);
    matrix_set_translation(p->m0, &v);
    RotMatrixYXZ_gte(&r, p->m0);
    if (e->len != 0) {
        for (i = 0; i < 3; i++) {
            p->m1->m[i][i] = e->base + e->rate * (p->cnt - e->start) / e->len;
        }
    } else {
        for (i = 0; i < 3; i++) {
            p->m1->m[i][i] = e->base;
        }
    }
    matrix_compose_gte(p->m0, p->m1, p->m0);
    matrix_compose_gte(&D_800FBE18, p->m0, p->m0);
    gte_set_matrix(p->m0);
    model_draw_all(buf, D_800E9628, t->c, 0xB);
    fx_timer_tick(&p->cnt, arg2);
    return 0;
}
