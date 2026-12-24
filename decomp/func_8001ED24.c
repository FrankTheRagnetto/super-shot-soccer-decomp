/* players_draw - Each frame draws every player (and object 22) in full 3D, or, for those not worth drawing, only works out where they are on screen. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"
typedef struct { u8 b[0x100]; } S100;
typedef struct { u8 b[0x168]; } S168;
extern S168 D_800EA428[];
extern S168 D_800EB3A0[];
extern S168 D_800EC318[];
extern S100 D_800F7D28[];
extern u8 D_800FA490[];
void player_model_draw(S100 *, u8, S168 *, S168 *);
void player_screen_pos_update(S100 *, u8);
void players_draw(void) {
    S168 *s2; S100 *s1; s32 i; S168 *p; u8 t;
    s2 = D_800EA428; s1 = D_800F7D28;
    for (i = 0; i < 0x17; i++) {
        t = D_800FA490[i];
        if (t != 3) {
            p = s2;
            if (t == 4) p = D_800EA428;
            if (t == 5) p = D_800EB3A0;
            if (i == 0x16) p = D_800EC318;
            player_model_draw(s1, i, p, s2);
            s2++;
            s1++;
        } else {
            player_screen_pos_update(s1, i);
            s2++;
            s1++;
        }
    }
}
