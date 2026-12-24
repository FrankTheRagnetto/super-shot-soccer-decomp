/* ball_draw - Draws the ball, spinning and at its current size, together with its shadow on the ground, and notes where the ball is on screen. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct {
    u16 flags;
    u8 pad0[0x16];
    s32 x;
    s32 y;
    s32 z;
    u8 pad2[0xDC];
} Obj;

typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;

typedef struct {
    u8 b[0x18];
} Blk18;

typedef struct {
    u8 b[0x2000];
} Blk2000;

extern Obj D_800F7D28[];
extern u8 D_800D0C18[];
extern u8 D_800F0F41;
extern u8 D_800F0F40;
extern u8 D_800FA478[];
extern u8 D_800F9430[];
extern u8 D_800FBE18[];
extern Blk18 D_800E9840[];
extern Blk2000 D_800ECE78[];
extern u8 D_800FB4C0[];
extern u8 D_800ECDC2[];
extern s32 D_800F0FA8;

int ball_shown_no_special();
void matrix_set_translation();
void ScaleMatrix_v3();
void RotMatrixYXZ_gte();
int matrix_compose_gte();
void gte_set_matrix();
void model_draw_prims();
void matrix_position_get();
int point_project_to_screen();

#define SP0 ((void *)0x1F800000)
#define SP1 ((void *)0x1F800020)
#define SP2 ((void *)0x1F800040)

void ball_draw(s32 arg0) {
    VECTOR v;
    s32 r;
    Blk18 *p;
    Blk2000 *q;

    r = ball_shown_no_special();
    v.vy = 0;
    v.vx = D_800F7D28[23].x >> 12;
    v.vz = D_800F7D28[23].y >> 12;
    matrix_set_translation(D_800D0C18, &v);
    if (D_800F0F41 < 0x17 && !(D_800F0F40 & 1)) {
        v.vy = -D_800F7D28[23].z >> 12;
    } else {
        v.vy = -((D_800F7D28[23].z + 0xF000) >> 12);
    }
    matrix_set_translation(SP0, &v);
    v.vz = 0;
    v.vy = 0;
    v.vx = 0;
    matrix_set_translation(SP1, &v);
    ScaleMatrix_v3(SP1, D_800FA478);
    RotMatrixYXZ_gte(D_800F9430, SP0);
    matrix_compose_gte(SP0, SP1, SP0);
    matrix_compose_gte(D_800FBE18, SP0, SP2);
    matrix_compose_gte(D_800FBE18, D_800D0C18, SP1);
    gte_set_matrix(SP1);
    p = D_800E9840;
    q = &D_800ECE78[arg0];
    if (r == 1) {
        model_draw_prims(p, q, arg0, 0xB);
    }
    p++;
    gte_set_matrix(SP2);
    if (r == 1) {
        model_draw_prims(p, q, arg0, 0xB);
    }
    matrix_position_get(SP2, D_800FB4C0);
    point_project_to_screen(D_800FB4C0, D_800ECDC2, D_800F0FA8);
}
