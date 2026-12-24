/* fx_model_grow_stretch_draw - Draws, each frame, a 3D shape on the player's spot that grows while spinning, stays for a while, then vanishes by stretching taller and getting thinner; used by special-move kinds 20 and 27. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;

typedef struct Obj {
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
    u8  pad24[0x100 - 0x24];
} Obj;

typedef struct {
    u16 a;
    u16 b;
    u16 c;
    u16 d;
    s16 e;
    u8 f;
    u8 g;
    u8 h;
    u8 pad[3];
    s32 i;
    s32 j;
} Step;

typedef struct {
    u8 pad[8];
    s32 p8;
    u8 pad2[0x18 - 0xC];
} Ent;

typedef struct {
    u16 a;
    u16 b;
    u16 c;
    u16 d;
    u8 f;
    u8 g;
    u8 pad[2];
    s32 i;
    s32 j;
} Step2;

typedef struct {
    MATRIX *m0;
    MATRIX *m4;
    MATRIX *m8;
    VECTOR *vC;
    SVECTOR *r10;
    MATRIX mat;
    SVECTOR pos;
    u16 count;
    u8 who;
} Mdl2;

typedef struct {
    MATRIX *m0;
    MATRIX *m4;
    MATRIX *m8;
    VECTOR *vC;
    SVECTOR *r10;
    MATRIX mat;
    u16 count;
    u8 who;
} Mdl;

extern Step2 D_800D50EC[];
extern Obj D_800F7D28[24];
extern s32 D_800E9628;
extern u8 D_800ECE78[][0x2000];
extern Ent D_800EC480[];
extern Ent D_800EC4F8[];
extern MATRIX D_800FBE18;

void matrix_set_translation();
void RotMatrixYXZ_gte();
int matrix_compose_gte();
int gte_set_matrix();
void model_draw_all();
void fx_timer_tick();

s32 fx_model_grow_stretch_draw(Mdl2 *arg0, u8 arg1, u8 arg2) {
    Step2 *tab;
    Obj *obj;
    u8 *pkt;
    Ent *ent;
    u16 a, b, c, d, cur;
    s16 k;
    s32 sx, sy;
    s16 rot;
    s32 j;
    MATRIX unused;
    VECTOR v;

    tab = &D_800D50EC[arg1];
    obj = &D_800F7D28[arg0->who];
    pkt = D_800ECE78[D_800E9628];
    if (arg2 == 1) {
        ent = &D_800EC480[tab->f];
    } else {
        ent = &D_800EC4F8[tab->f];
    }
    a = tab->a;
    b = tab->b;
    c = tab->c;
    d = tab->d;
    cur = arg0->count;
    if (cur >= a + b + c + d) {
        return 1;
    }
    if (cur >= a + b + c) {
        k = cur - a - b - c;
        sy = tab->i + tab->i * k / d;
        sx = tab->i;
        for (j = 0; j < k; j++) {
            sx >>= 1;
        }
        rot = 0;
    } else if (cur >= a + b) {
        sx = tab->i;
        sy = sx;
        rot = 0;
    } else if (arg0->count > tab->a) {
        k = cur - a;
        if (b != 0) {
            sy = tab->i * k / b;
            rot = (tab->g * (k << 12)) / b;
        } else {
            sy = 0x1000;
            rot = 0;
        }
        sx = sy;
    } else if (arg0->count == tab->a) {
        k = cur - a;
        if (b != 0) {
            sy = tab->i * k / b;
            rot = (tab->g * (k << 12)) / b;
        } else {
            sy = 0x1000;
            rot = 0;
        }
        sx = sy;
        arg0->pos.vx = obj->x >> 12;
        arg0->pos.vy = -obj->z >> 12;
        arg0->pos.vz = obj->y >> 12;
        arg0->pos.pad = obj->unk0A;
    } else {
        fx_timer_tick(&arg0->count, arg2);
        return 0;
    }
    *arg0->m8 = arg0->mat;
    arg0->m8->m[0][0] = sx;
    arg0->m8->m[1][1] = sy;
    arg0->m8->m[2][2] = sx;
    v.vx = 0;
    v.vy = 0;
    v.vz = tab->j >> 12;
    matrix_set_translation(arg0->m4, &v);
    arg0->r10->vx = 0;
    arg0->r10->vy = rot;
    arg0->r10->vz = 0;
    RotMatrixYXZ_gte(arg0->r10, arg0->m4);
    arg0->vC->vx = arg0->pos.vx;
    arg0->vC->vy = arg0->pos.vy;
    arg0->vC->vz = arg0->pos.vz;
    matrix_set_translation(arg0->m0, arg0->vC);
    arg0->r10->vx = 0;
    arg0->r10->vy = arg0->pos.pad;
    arg0->r10->vz = 0;
    RotMatrixYXZ_gte(arg0->r10, arg0->m0);
    matrix_compose_gte(arg0->m4, arg0->m8, arg0->m4);
    matrix_compose_gte(arg0->m0, arg0->m4, arg0->m0);
    matrix_compose_gte(&D_800FBE18, arg0->m0, arg0->m0);
    gte_set_matrix(arg0->m0);
    model_draw_all(pkt, D_800E9628, ent->p8, 0xB);
    fx_timer_tick(&arg0->count, arg2);
    return 0;
}
