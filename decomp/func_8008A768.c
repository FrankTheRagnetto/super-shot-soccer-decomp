/* team_player_roles_set - Fills a team's 11 players' tactical roles from its formation number and style (one of three tables). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

extern u8 D_80102E28[][11];
extern u8 D_800DD204[][11];
extern u8 D_800DD2A0[][11];
extern u8 D_800DD33C[][11];

void team_player_roles_set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 i;

    for (i = 0; i < 11; i++) {
        switch (arg4) {
        case 0:
            D_80102E28[arg0][i] = D_800DD204[arg3][i];
            break;
        case 1:
            D_80102E28[arg0][i] = D_800DD2A0[arg3][i];
            break;
        case 2:
            D_80102E28[arg0][i] = D_800DD33C[arg3][i];
            break;
        }
    }
}
