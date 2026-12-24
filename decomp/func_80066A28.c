/* shotfx_spark_stream_init - Prepares a stream of particles that will come from the ball or from one of the player's feet, by working out where that point is at the start (special moves 5, 12, 14, 21 and 28). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 spin; SVECTOR rot;
    u8 pad10[0x18 - 0x10];
    s32 x; s32 y; s32 z;
    u8 pad24[0x100 - 0x24];
} Obj;
extern Obj D_800F7D28[24];
extern Obj D_800F9428;
typedef struct { u8 pad[0x16]; u8 on; u8 pad17; } Mode;
extern Mode D_800D4E64[];
extern MATRIX D_800FBE18;
extern MATRIX D_800D0CF8[];
extern VECTOR D_800DB384[];
extern SVECTOR D_800FA660[][15];
extern VECTOR D_800FB128[];
typedef struct {
    s32 u0;
    MATRIX *m0; MATRIX *m1; MATRIX *m2; MATRIX *m3; MATRIX *m4; MATRIX *m5;
    VECTOR *vec; VECTOR *out;
    u8 pad24[0x27C - 0x24];
    MATRIX mat;
    SVECTOR sv;
    u8 pad2A4[2];
    u8 who;
} Ent;
void matrix_set_translation();
int RotMatrixZYX_gte();
int matrix_compose_gte();
void matrix_position_get();
int memset();

void shotfx_spark_stream_init(Ent *e, u16 arg1, u8 mode)
{
    Mode *md = &D_800D4E64[mode];
    Obj *p;
    SVECTOR *r;
    VECTOR *o;
    s32 i;
    s16 one;

    if (md->on != 0) {
        p = &D_800F7D28[e->who];
        e->vec->vx = p->x >> 12;
        e->vec->vy = 0;
        e->vec->vz = p->y >> 12;
        *e->m0 = e->mat;
        *e->m1 = D_800FBE18;
        *e->m2 = e->mat;
        *e->m3 = e->mat;
        *e->m4 = e->mat;
        *e->m5 = e->mat;
        matrix_set_translation(e->m0, e->vec);
        matrix_set_translation(e->m2, &D_800FB128[e->who]);
        matrix_set_translation(e->m3, &D_800DB384[0]);
        matrix_set_translation(e->m4, &D_800DB384[1]);
        matrix_set_translation(e->m5, &D_800DB384[2]);
        r = D_800FA660[e->who];
        RotMatrixZYX_gte(&p->rot, e->m0);
        r += 8;
        RotMatrixZYX_gte(r++, e->m2);
        RotMatrixZYX_gte(r++, e->m3);
        RotMatrixZYX_gte(r++, e->m4);
        RotMatrixZYX_gte(r, e->m5);
        matrix_compose_gte(e->m0, &D_800D0CF8[e->who], e->m0);
        matrix_compose_gte(e->m0, e->m2, e->m0);
        matrix_compose_gte(e->m0, e->m3, e->m0);
        matrix_compose_gte(e->m0, e->m4, e->m0);
        matrix_compose_gte(e->m0, e->m5, e->m0);
        matrix_position_get(e->m0, e->out);
        o = e->out;
        e->sv.vx = o->vx >> 12;
        e->sv.vy = o->vy >> 12;
        e->sv.vz = o->vz >> 12;
    } else {
        p = &D_800F9428;
        e->sv.vx = p->x >> 12;
        e->sv.vy = (-p->z >> 12) - 15;
        e->sv.vz = p->y >> 12;
    }
    e->sv.pad = arg1;
    memset(&e->mat, 0, 0x20);
    one = 0x1000;
    for (i = 2; i >= 0; i--) {
        e->mat.m[i][i] = one;
    }
}
