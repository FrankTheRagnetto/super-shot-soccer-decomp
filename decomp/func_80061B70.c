/* shotfx_patch_corners_at_target - Works out the four corners of the patch of pitch where the kind-24 special effect (the wall in front of the ball carrier) throws its particles, turned and placed on the spot the move is aimed at. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx; s32 vy; s32 vz; s32 pad; } VECTOR;
typedef struct { s16 vx; s16 vy; s16 vz; s16 pad; } SVECTOR;
typedef struct { s32 x; s32 y; s32 z; } P3;
typedef struct { u8 pad[4]; s16 x[4]; s16 z[4]; u16 rot; u8 pad16[2]; } Ent;
typedef struct {
    MATRIX *m0;
    MATRIX *m1;
    VECTOR *v;
    u8 pad0C[0x1B4 - 0x0C];
    P3 pos[4];
} W;
extern Ent D_800D49B4[];
extern s32 D_800FC388[];
void memset();
void matrix_set_translation();
long RotMatrixYXZ_gte();
void matrix_compose_gte();
void matrix_position_get();

void shotfx_patch_corners_at_target(W *w, u8 arg1) {
    VECTOR out;
    SVECTOR rot;
    Ent *e;
    s32 i;
    s32 j;

    e = &D_800D49B4[arg1];
    for (i = 0; i < 4; i++) {
        w->v->vx = e->x[i];
        w->v->vy = 0;
        w->v->vz = e->z[i];
        memset(w->m0, 0, 0x20);
        memset(w->m1, 0, 0x20);
        for (j = 0; j < 3; j++) {
            w->m0->m[j][j] = 0x1000;
        }
        matrix_set_translation(w->m0, w->v);
        rot.vx = 0;
        rot.vz = 0;
        rot.vy = e->rot;
        RotMatrixYXZ_gte(&rot, w->m1);
        matrix_compose_gte(w->m1, w->m0, w->m0);
        w->v->vx = D_800FC388[0] >> 12;
        w->v->vy = 0;
        w->v->vz = D_800FC388[1] >> 12;
        memset(w->m1, 0, 0x20);
        for (j = 0; j < 3; j++) {
            w->m1->m[j][j] = 0x1000;
        }
        matrix_set_translation(w->m1, w->v);
        matrix_compose_gte(w->m1, w->m0, w->m0);
        matrix_position_get(w->m0, &out);
        w->pos[i].x = out.vx >> 12;
        w->pos[i].y = 0;
        w->pos[i].z = out.vz >> 12;
    }
}
