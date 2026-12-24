/* fx02_model_orbit_draw - Draws, each frame, a 3D shape that circles around the shooter while spinning and changing size, for special-shot kind 2, and says when it is finished. */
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
typedef struct {
    u16 a; u16 b; u16 c; u16 pad6; s32 s8_; s32 sc; s16 r0; s16 r1; u16 ang0; s16 angv;
    u16 angd; u16 rad0; u16 rad1; u8 idx; u8 pad1F;
} Tbl;
extern Tbl D_800D517C[];
typedef struct { s32 u0; s32 u4; s32 u8_; s32 pad[3]; } Q;
extern Q D_800EC480[];
extern Q D_800EC4F8[];
extern u8 D_800ECE78[][0x2000];
extern s32 D_800E9628;
extern MATRIX D_800FBE18;
typedef struct {
    MATRIX *m0; MATRIX *m1; MATRIX *m2; MATRIX *m3; VECTOR *vec; SVECTOR *sv;
    MATRIX mat;
    s32 scale;
    s16 rad; s16 ang; s16 rot;
    u16 cnt; u8 who;
} Ent;
void fx_timer_tick(u16 *, u8);
s32 special_fx_is_frozen(u8);
int rcos_v3();
int rsin();
void RotMatrixYXZ_gte();
void matrix_set_translation();
void matrix_compose_gte();
void gte_set_matrix();
void model_draw_all();

s32 fx02_model_orbit_draw(Ent *e, u8 sel, u8 side)
{
    Tbl *t = &D_800D517C[sel];
    Obj *p = &D_800F7D28[e->who];
    u8 *buf = D_800ECE78[D_800E9628];
    Q *q;
    u32 a;
    s32 s;
    u16 cnt;
    u16 i;
    s32 j;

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
        if (special_fx_is_frozen(side) == 0) {
            e->rad = t->rad1;
            e->rot += t->r1;
            e->rot %= 0x1000;
            e->ang += t->angd;
            e->ang %= 0x1000;
            e->scale = t->sc;
        }
    } else {
        u16 n;
        s32 k;
        if (cnt < a) {
            fx_timer_tick(&e->cnt, side);
            return 0;
        }
        n = cnt - a;
        k = n;
        i = n;
        if (special_fx_is_frozen(side) == 0) {
            if (t->b != 0) {
                e->rot = 0;
                for (j = 0; j < n; j++) {
                    e->rot += t->r0 + (t->r1 - t->r0) * j / t->b;
                }
                e->rot %= 0x1000;
                e->rad = t->rad0 + (t->rad1 - t->rad0) * n / t->b;
                e->scale = t->s8_ + (t->sc - t->s8_) * n / t->b;
            } else {
                e->rot = t->r0 * i;
                e->rad = t->rad1;
                e->scale = t->sc;
            }
            e->ang = p->unk0A + (t->ang0 + t->angv * i);
            e->ang %= 0x1000;
        }
    }
    *e->m1 = D_800FBE18;
    *e->m3 = e->mat;
    for (j = 0; j < 3; j++) {
        e->m3->m[j][j] = e->scale;
    }
    e->vec->vx = e->rad * rcos_v3(e->ang) >> 12;
    e->vec->vy = 0;
    e->vec->vz = -e->rad * rsin(e->ang) >> 12;
    matrix_set_translation(e->m0, e->vec);
    e->sv->vx = 0;
    e->sv->vy = e->rot;
    e->sv->vz = 0;
    RotMatrixYXZ_gte(e->sv, e->m0);
    *e->m2 = e->mat;
    e->vec->vx = p->x >> 12;
    e->vec->vy = -p->z >> 12;
    e->vec->vz = p->y >> 12;
    matrix_set_translation(e->m2, e->vec);
    matrix_compose_gte(e->m0, e->m3, e->m0);
    matrix_compose_gte(e->m2, e->m0, e->m0);
    matrix_compose_gte(e->m1, e->m0, e->m0);
    gte_set_matrix(e->m0);
    model_draw_all(buf, D_800E9628, q->u8_, 0xB);
    fx_timer_tick(&e->cnt, side);
    return 0;
}
