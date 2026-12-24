/* team_skill_levels_set - Before each match sets how strong each team plays (level 0-15): against the computer the player's side is fixed at 10 and the computer's level grows with the difficulty and the competition round; otherwise both sides get the same level from the difficulty. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

extern u8 D_8010C53F;
extern u8 D_800E9664;
extern u8 D_800ECDF9;
extern u8 D_800F9550;
extern s16 D_800F0E84;
extern s16 D_800F0E8C;
extern u8 D_800D1C1C[];
extern u8 D_800D1C14[];
extern u8 D_800D1C00[][4];
extern u8 D_800D1BDC[][7];

void team_skill_levels_set(void) {
    u8 k = D_8010C53F;
    u8 m;

    if (D_800E9664 == 1) {
        D_800F0E84 = 10;
        m = D_800F9550;
        switch (D_800ECDF9) {
        case 0:
            D_800F0E8C = D_800D1C1C[k];
            break;
        case 1:
            D_800F0E8C = D_800D1BDC[k][m];
            break;
        case 2:
            D_800F0E8C = D_800D1C14[k];
            break;
        case 3:
            D_800F0E8C = D_800D1C00[k][m];
            break;
        }
    } else {
        D_800F0E84 = D_800F0E8C = D_800D1C1C[k];
    }
}
