/* fx08_model_rise_draw - Draws, each frame, a tilted 3D shape that climbs from the ground near the player who fired special kind 8 (the special pass) to high above him, stays there, then ends. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
/* proven where DEFINED, not always right for this caller (Z1 2/12): result used -> `int f();`; a narrow (s16/u8) argument the target does not extend -> no prototype; a scalar here may be indexed as an array */
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 spin; s16 unk08; s16 unk0A; s16 unk0C;
    u8 pad0E[0x18 - 0x0E];
    s32 x; s32 y; s32 z;
    u8 pad24[0x100 - 0x24];
} Obj;
extern Obj D_800F7D28[24];
typedef struct { u16 a; u16 b; u16 c; u8 idx; u8 pad7; u16 h; u16 padA; s32 c_; s32 d; } Tbl;
extern Tbl D_800D52FC[];
typedef struct { s32 u0; s32 u4; s32 u8_; s32 pad[3]; } Q;
extern Q D_800EC480[];
extern Q D_800EC4F8[];
extern u8 D_800ECE78[][0x2000];
extern s32 D_800E9628;
extern MATRIX D_800FBE18;
typedef struct {
    MATRIX *m0; MATRIX *m1; MATRIX *m2; MATRIX *m3; VECTOR *vec; SVECTOR *sv;
    s32 u18; MATRIX mat;
    s32 px, py, pz, u48;
    s32 ox, oy, oz, u58;
    u16 cnt; u8 who;
} Ent;
void fx_timer_tick(u16 *, u8);
int ratan2_v4();
int RotMatrixYXZ_gte();
int matrix_set_translation();
int matrix_compose_gte();
int gte_set_matrix();
int model_draw_all();

s32 fx08_model_rise_draw(Ent *e, u8 sel, u8 side)
{
    s32 pad[12];
    VECTOR v;
    Tbl *t = &D_800D52FC[sel];
    Obj *p = &D_800F7D28[e->who];
    u8 *buf = D_800ECE78[D_800E9628];
    Q *q;
    u32 a;
    s32 s;
    u16 cnt;
    s16 i;
    s32 j;
    s32 r1, r2;

    if (side == 1) {
        q = &D_800EC480[t->idx];
    } else {
        q = &D_800EC4F8[t->idx];
    }
    a = t->a;
    s = a + t->b;
    cnt = e->cnt;
    if (cnt >= s + t->c) {
        return 1;
    }
    if (cnt >= s) {
        i = cnt - s;
        if (i == 0) {
            e->px = 0;
            e->py = -(t->d >> 12);
            e->pz = 0;
        }
        v.vx = e->px - e->ox;
        v.vy = e->py - e->oy;
        v.vz = e->pz - e->oz;
    } else {
        if (cnt < a) {
            fx_timer_tick(&e->cnt, side);
            return 0;
        }
        i = cnt - a;
        e->px = 0;
        r1 = -((t->d * i) / t->b >> 12);
        e->py = r1;
        r2 = (t->c_ * (t->b - i)) / t->b >> 12;
        e->pz = r2;
        v.vx = e->px - e->ox;
        v.vy = e->py - e->oy;
        v.vz = e->pz - e->oz;
        e->ox = e->px;
        e->oy = e->py;
        e->oz = e->pz;
        e->u58 = e->u48;
        if (i == 0) {
            fx_timer_tick(&e->cnt, side);
            return 0;
        }
    }
    v.vx = 0;
    v.vy = -(t->d >> 12);
    v.vz = t->c_ >> 12;
    if (v.vz != 0) {
        e->sv->vx = ratan2_v4(v.vy, v.vz);
    } else {
        e->sv->vx = 0;
    }
    e->sv->vy = 0;
    e->sv->vz = 0;
    *e->m1 = D_800FBE18;
    *e->m0 = e->mat;
    *e->m2 = e->mat;
    *e->m3 = e->mat;
    for (j = 0; j < 3; j++) {
        e->m3->m[j][j] = t->h;
    }
    e->vec->vx = 0;
    e->vec->vy = e->py;
    e->vec->vz = e->pz;
    matrix_set_translation(e->m0, e->vec);
    RotMatrixYXZ_gte(e->sv, e->m0);
    e->vec->vx = p->x >> 12;
    e->vec->vy = -p->z >> 12;
    e->vec->vz = p->y >> 12;
    e->sv->vx = 0;
    e->sv->vy = p->unk0A;
    e->sv->vz = 0;
    matrix_set_translation(e->m2, e->vec);
    RotMatrixYXZ_gte(e->sv, e->m2);
    matrix_compose_gte(e->m0, e->m3, e->m0);
    matrix_compose_gte(e->m2, e->m0, e->m0);
    matrix_compose_gte(e->m1, e->m0, e->m0);
    gte_set_matrix(e->m0);
    model_draw_all(buf, D_800E9628, q->u8_, 0xB);
    fx_timer_tick(&e->cnt, side);
    return 0;
}
