/* fx_anchor_point_update - Each frame works out the spot where an effect must sit (the ball, the goalkeeper's hand, or a player's hand or head) in the 3D world and on the screen, for special kinds 4 and 29. */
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
extern Obj D_800F8828;
extern Obj D_800F9428;
extern u8 D_800D5250[];
extern MATRIX D_800FBE18;
extern MATRIX D_800D0CF8[];
extern MATRIX D_800D0E58;
extern VECTOR D_800DB2E4[];
extern SVECTOR D_800FA660[][15];
extern SVECTOR D_800FAB88[];
extern VECTOR D_800FB128[];
extern VECTOR D_800FB1D8;
extern u16 D_800FC404[];
extern VECTOR D_800FC410;
extern s32 D_800F0FA8;
typedef struct {
    MATRIX *m0; MATRIX *m1; MATRIX *m2; MATRIX *m3; MATRIX *m4; MATRIX *m5; MATRIX *m6;
    VECTOR *vec; s32 u20; VECTOR *out;
    MATRIX mat;
    u8 who;
} Ent;
void *object_screen_pos_get(u8);
int matrix_set_translation();
void RotMatrixYXZ_gte();
void RotMatrixZYX_gte();
int matrix_compose_gte();
int matrix_position_get();
void point_project_to_screen();

s32 fx_anchor_point_update(Ent *e, u8 mode)
{
    u16 loc[3];
    u8 *t = &D_800D5250[mode];
    Obj *p;
    SVECTOR *r;
    VECTOR *v;
    MATRIX *m;
    s32 i;
    u16 *d;
    u16 *s;

    switch (*t) {
    case 0:
        p = &D_800F9428;
        D_800FC410.vx = p->x;
        D_800FC410.vy = -p->z;
        D_800FC410.vz = p->y;
        for (i = 0; i < 3; i++) {
            D_800FC404[i] = ((u16 *)object_screen_pos_get(0x17))[i];
        }
        return 0;
    case 2:
        if (e->who >= 11) {
            p = &D_800F8828;
            v = &D_800FB1D8;
            r = D_800FAB88;
            m = &D_800D0E58;
        } else {
            p = D_800F7D28;
            v = D_800FB128;
            r = D_800FA660[0];
            m = D_800D0CF8;
        }
        break;
    case 1:
    case 3:
        p = &D_800F7D28[e->who];
        v = &D_800FB128[e->who];
        r = D_800FA660[e->who];
        m = &D_800D0CF8[e->who];
        break;
    default:
        for (i = 0; i < 3; i++) {
            D_800FC404[i] = ((u16 *)object_screen_pos_get(0x17))[i];
        }
        return 0;
    }
    *e->m0 = e->mat;
    *e->m1 = D_800FBE18;
    *e->m2 = e->mat;
    *e->m3 = e->mat;
    *e->m4 = e->mat;
    *e->m5 = e->mat;
    *e->m6 = e->mat;
    if (*t == 1 || *t == 2) {
        e->vec->vx = p->x >> 12;
        e->vec->vy = 0;
        e->vec->vz = p->y >> 12;
        matrix_set_translation(e->m0, e->vec);
        matrix_set_translation(e->m2, v);
        matrix_set_translation(e->m3, &D_800DB2E4[0]);
        matrix_set_translation(e->m4, &D_800DB2E4[3]);
        matrix_set_translation(e->m5, &D_800DB2E4[4]);
        matrix_set_translation(e->m6, &D_800DB2E4[5]);
        RotMatrixYXZ_gte(&p->rot, e->m0);
        RotMatrixZYX_gte(r++, e->m3);
        r++;
        RotMatrixZYX_gte(r++, e->m4);
        RotMatrixZYX_gte(r++, e->m5);
        RotMatrixZYX_gte(r++, e->m6);
        RotMatrixZYX_gte(r + 3, e->m2);
        matrix_compose_gte(e->m0, m, e->m0);
        matrix_compose_gte(e->m0, e->m2, e->m0);
        matrix_compose_gte(e->m0, e->m3, e->m0);
        matrix_compose_gte(e->m0, e->m4, e->m0);
        matrix_compose_gte(e->m0, e->m5, e->m0);
        matrix_compose_gte(e->m0, e->m6, e->m0);
    } else if (*t == 3) {
        e->vec->vx = p->x >> 12;
        e->vec->vy = 0;
        e->vec->vz = p->y >> 12;
        matrix_set_translation(e->m0, e->vec);
        matrix_set_translation(e->m2, v);
        matrix_set_translation(e->m3, &D_800DB2E4[0]);
        matrix_set_translation(e->m4, &D_800DB2E4[2]);
        RotMatrixYXZ_gte(&p->rot, e->m0);
        RotMatrixZYX_gte(r++, e->m3);
        RotMatrixZYX_gte(r++, e->m4);
        RotMatrixZYX_gte(r + 6, e->m2);
        matrix_compose_gte(e->m0, m, e->m0);
        matrix_compose_gte(e->m0, e->m2, e->m0);
        matrix_compose_gte(e->m0, e->m3, e->m0);
        matrix_compose_gte(e->m0, e->m4, e->m0);
    }
    matrix_position_get(e->m0, e->out);
    D_800FC410.vx = e->out->vx;
    D_800FC410.vy = e->out->vy;
    D_800FC410.vz = e->out->vz;
    matrix_compose_gte(e->m1, e->m0, e->m0);
    matrix_position_get(e->m0, e->out);
    point_project_to_screen(e->out, loc, D_800F0FA8);
    d = D_800FC404;
    s = loc;
    for (i = 0; i < 3; i++) {
        *d++ = *s++;
    }
    return 0;
}
