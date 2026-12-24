/* goal_scene_side_pieces_draw_unused - Unused: would draw only the two side pieces of the goal-scene 3D model; the game draws them with 8008BD8C instead. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 a; s32 b; s32 c; s32 d; s32 e; } GsOT;
typedef struct { u32 attribute; s32 *coord2; u32 *tmd; u32 id; } GsDOBJ5;
extern s32 D_800E9628;
extern GsOT D_800ECE48[];
extern s32 D_800F7C98;
extern GsDOBJ5 D_80102DF8;
extern s32 D_801033B8;
extern s32 D_801034D8;
void coord_set_rotation(void *, void *);
void GsSetRefView2(void *);
void GsGetLws(s32 *, MATRIX *, MATRIX *);
void GsSetLightMatrix(MATRIX *);
void GsSetLsMatrix_v3(MATRIX *);
void GsSortObject5J(GsDOBJ5 *, GsOT *, s32, void *);

void goal_scene_side_pieces_draw_unused(void) {
    MATRIX ls;
    MATRIX lw;

    coord_set_rotation(&D_801034D8, &D_801033B8);
    GsSetRefView2(&D_800F7C98);
    GsGetLws(D_80102DF8.coord2, &lw, &ls);
    GsSetLightMatrix(&lw);
    GsSetLsMatrix_v3(&ls);
    GsSortObject5J(&D_80102DF8, &D_800ECE48[D_800E9628], 6, (void *)0x1F800000);
}
