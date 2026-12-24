/* shotfx_rising_model_draw - Draws, each frame, the 3D shape of a special-shot effect that shoots upward (getting taller and thinner) from the ball, the player or his goalkeeper, and says when it has finished. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { u8 pad[0xA]; s16 unk0A; u8 pad2[0x18 - 0xC]; s32 x; s32 y; s32 z; u8 pad3[0x100 - 0x24]; } Obj;
typedef struct { MATRIX *m0; MATRIX *m1; s32 unk8; u16 cnt; u8 who; } Thing;
typedef struct { u16 start; u16 len; u8 idx; u8 mode; } Ent6;
typedef struct { s32 a; s32 b; s32 c; s32 d[3]; } Ent18;

extern Ent6 D_800D4810[];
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

s32 shotfx_rising_model_draw(Thing *p, u8 arg1, u8 arg2) {
    u8 *buf;
    Ent6 *e;
    Ent18 *t;
    Obj *o;
    VECTOR v;
    SVECTOR r;
    s32 i;
    u16 d;

    e = &D_800D4810[arg1];
    buf = D_800ECE78 + (D_800E9628 << 13);
    if (e->mode != 0) {
        if (e->mode == 1) {
            o = &D_800F7D28[p->who];
        } else if (p->who >= 11) {
            o = &D_800F7D28[11];
        } else {
            o = &D_800F7D28[0];
        }
    } else {
        o = &D_800F7D28[23];
    }
    if (p->cnt >= e->start + e->len) {
        return 1;
    }
    if (p->cnt < e->start) {
        fx_timer_tick(&p->cnt, arg2);
        return 0;
    }
    d = p->cnt - e->start;
    if (arg2 == 1) {
        t = &D_800EC480[e->idx];
    } else {
        t = &D_800EC4F8[e->idx];
    }
    memset(p->m0, 0, 0x20);
    memset(p->m1, 0, 0x20);
    for (i = 0; i < 3; i++) {
        p->m0->m[i][i] = 0x1000;
        p->m1->m[i][i] = 0x1000;
    }
    if (d != 0) {
        p->m1->m[0][0] = 0xA000 / (d * 3);
        p->m1->m[2][2] = 0xA000 / (d * 3);
    } else {
        p->m1->m[0][0] = 0;
        p->m1->m[2][2] = 0;
    }
    p->m1->m[1][1] = d * 0xF5;
    v.vx = o->x >> 12;
    v.vy = -o->z >> 12;
    v.vz = o->y >> 12;
    matrix_set_translation(p->m0, &v);
    r.vx = 0;
    r.vy = (d * 150) % 0x1000;
    r.vy = o->unk0A;
    r.vz = 0;
    RotMatrixYXZ_gte(&r, p->m0);
    matrix_compose_gte(&D_800FBE18, p->m0, p->m0);
    matrix_compose_gte(p->m0, p->m1, p->m0);
    gte_set_matrix(p->m0);
    model_draw_all(buf, D_800E9628, t->c, 0xB);
    fx_timer_tick(&p->cnt, arg2);
    return 0;
}
