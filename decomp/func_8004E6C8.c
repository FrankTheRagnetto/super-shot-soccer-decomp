/* most_advanced_player_x_unused - Unused leftover: would tell how far up the pitch the most advanced player of either team is, in the direction of the side in play; nothing in the game calls it. (name and description are a best reading, not yet confirmed) */
#include "m2c_macros.h"
typedef unsigned short u16; typedef int s32;
typedef struct { u16 flags; char pad[0x16]; s32 v; char pad2[0x100 - 0x1C]; } P;
extern P D_800F7E28[];
s32 attack_dir_of_side_in_play(void);

s32 most_advanced_player_x_unused(void) {
    P *p;
    u16 i;
    s32 best;

    p = D_800F7E28;
    if (attack_dir_of_side_in_play() == 0) {
        best = 0x01C00000;
        for (i = 0; i < 22; p++, i++) {
            if ((p->flags & 0x8000) && i != 0 && i != 11) {
                if (p->v < best) {
                    best = p->v;
                }
            }
        }
    } else {
        best = -0x01C00000;
        for (i = 0; i < 22; p++, i++) {
            if ((p->flags & 0x8000) && i != 0 && i != 11) {
                if (best < p->v) {
                    best = p->v;
                }
            }
        }
    }
    return best;
}
