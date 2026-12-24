/* shotfx_goal_fx_init - Prepares the effect of goalkeeper special kind 31 in front of the shooting team's goal (beside its keeper), switched off until the keeper's catch moment. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
#include "m2c_macros.h"

typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    u8 pad0[0x98];
    s16 x98;
    s8 x9A;
    u8 pad9B;
} Sub8006D8C4;

typedef struct {
    u8 pad0[0x14];
    MATRIX mat;
    s16 x34;
    s16 x36;
    s16 x38;
    u8 pad3A[2];
    Sub8006D8C4 sub[3];
    u8 pad[0x210 - 0x3C - 3 * 0x9C];
    u16 x210;
    u8 x212;
} Obj8006D8C4;

typedef struct {
    u8 pad0[0x18];
    s32 x18;
    s32 x1C;
    s32 x20;
    u8 pad24[0xDC];
} Plr8006D8C4;

extern Plr8006D8C4 D_800F7D28[];

s32 player_attack_dir(s32);
void memset(void *, s32, s32);

void shotfx_goal_fx_init(Obj8006D8C4 *arg0) {
    Plr8006D8C4 *plr;
    s32 off;
    Sub8006D8C4 *sub;
    MATRIX *mat;
    s32 i;
    s32 idx;

    idx = 0;
    if (arg0->x212 >= 11) {
        idx = 11;
    }
    plr = &D_800F7D28[idx];
    if (player_attack_dir(idx) == 1) {
        off = -200;
    } else {
        off = 200;
    }
    arg0->x210 = 0xFFFF;
    sub = arg0->sub;
    arg0->x34 = off + (plr->x18 >> 12);
    mat = &arg0->mat;
    arg0->x36 = -plr->x20 >> 12;
    arg0->x38 = plr->x1C >> 12;
    i = 2;
    do {
        i--;
        sub->x9A = 0;
        sub->x98 = 0;
        sub++;
    } while (i >= 0);
    memset(mat, 0, 0x20);
    for (i = 0; i < 3; i++) {
        mat->m[i][i] = 0x1000;
    }
}
