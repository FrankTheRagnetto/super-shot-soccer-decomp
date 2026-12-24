/* player_nearest_landing_selectable - Finds the team's selectable player closest to where a kicked ball will come down (or where the carrier will be in 15 frames), so control goes to the one who can reach it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct { u8 b[256]; } Rec256;
extern Rec256 D_800F7D28[];
extern u32 D_800F0FB8[];
int player_selectable(Rec256 *);

u8 player_nearest_landing_selectable(u8 arg0) {
    u8 i;
    u8 best;
    u32 min;

    min = -1;
    for (i = arg0; i < arg0 + 10; i++) {
        if (player_selectable(&D_800F7D28[i]) == 0) {
            if (D_800F0FB8[i] < min) {
                min = D_800F0FB8[i];
                best = i;
            }
        }
    }
    return best;
}
