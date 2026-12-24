/* fx_model_on_ball_unused - Would draw a special-shot 3D shape sitting on the ball and tilted along its flight, but nothing in the game calls it. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;

typedef struct {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;
    s16 spin;
    s16 unk08;
    s16 unk0A;
    u8  pad0C[0x18 - 0x0C];
    s32 x;
    s32 y;
    s32 z;
} Obj;

typedef struct {
    MATRIX *m0;
    MATRIX *m1;
    MATRIX *m2;
    MATRIX *m3;
    VECTOR *v;
    SVECTOR *rot;
    s32 unk18;
    MATRIX mat;
    s16 x;
    s16 y;
    s16 z;
    u16 counter;
} Ent;

typedef struct {
    u16 start;
    u16 len;
    u16 scale;
    u16 pad6;
    s16 unk8;
    u8  idx;
    u8  padB;
} Anim;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8  pad[0x18 - 0xC];
} Mdl;

extern Anim D_800D5164[];
extern s32 D_800E9628;
extern Mdl D_800EC480[];
extern Mdl D_800EC4F8[];
extern u8 D_800ECE78[][0x2000];
extern Obj D_800F9428;
extern MATRIX D_800FBE18;

void fx_timer_tick(u16 *, u8);
void matrix_set_translation();
void matrix_compose_gte();
void gte_set_matrix();
void model_draw_all();
int SquareRoot0_v3();
int ratan2_v4();
void RotMatrixYXZ_gte();

s32 fx_model_on_ball_unused(Ent *e, u8 arg1, u8 arg2) {
    Obj *b;
    Anim *a;
    u8 *pkt;
    Mdl *q;
    VECTOR v;
    s32 i;
    s32 d;

    a = &D_800D5164[arg1];
    b = &D_800F9428;
    pkt = D_800ECE78[D_800E9628];
    if (arg2 == 1) {
        q = &D_800EC480[a->idx];
    } else {
        q = &D_800EC4F8[a->idx];
    }
    if (e->counter >= a->start + a->len) {
        return 1;
    }
    if (e->counter < a->start) {
        fx_timer_tick(&e->counter, arg2);
        return 0;
    }
    {
        *e->m1 = D_800FBE18;
        *e->m3 = e->mat;
        for (i = 0; i < 3; i++) {
            e->m3->m[i][i] = a->scale;
        }
        e->v->vx = 0;
        e->v->vy = 0;
        e->v->vz = a->unk8;
        *e->m0 = e->mat;
        matrix_set_translation(e->m0, e->v);
        e->v->vx = e->x;
        e->v->vy = 0;
        e->v->vz = e->z;
        *e->m2 = e->mat;
        matrix_set_translation(e->m2, e->v);
        v.vx = (b->x >> 12) - e->x;
        v.vy = (-b->z >> 12) - e->y;
        v.vz = (b->y >> 12) - e->z;
        d = v.vx * v.vx + v.vz * v.vz;
        if (d != 0) {
            e->rot->vx = ratan2_v4(v.vy, SquareRoot0_v3(d));
        } else {
            e->rot->vx = 0;
        }
        e->rot->vy = b->unk0A;
        e->rot->vz = 0;
        RotMatrixYXZ_gte(e->rot, e->m2);
        matrix_compose_gte(e->m3, e->m0, e->m0);
        matrix_compose_gte(e->m2, e->m0, e->m0);
        matrix_compose_gte(e->m1, e->m0, e->m0);
        gte_set_matrix(e->m0);
        model_draw_all(pkt, D_800E9628, q->unk8, 0xB);
        e->x = b->x >> 12;
        e->y = -b->z >> 12;
        e->z = b->y >> 12;
    }
    fx_timer_tick(&e->counter, arg2);
    return 0;
}
