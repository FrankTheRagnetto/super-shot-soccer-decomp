/* player_detail_levels_set - Each frame chooses which players are drawn in full 3D: those on screen, the ball carrier and the two controlled players; the others only get their screen position worked out. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"
extern u8 D_800E974C;
extern u8 D_800E974D;
extern u8 D_800F0F42;
extern u8 D_800F9530[];
extern u8 D_800FA490[];

void player_detail_levels_set(void) {
    u16 i;

    for (i = 0; i < 0x16; i++) {
        if (D_800F9530[i] == 1) {
            D_800FA490[i] = 0;
        } else {
            D_800FA490[i] = 3;
        }
    }
    if (D_800F0F42 < 0x17) {
        D_800FA490[D_800F0F42] = 0;
    }
    if (D_800E974C < 0x17) {
        D_800FA490[D_800E974C] = 0;
    }
    if (D_800E974D < 0x17) {
        D_800FA490[D_800E974D] = 0;
    }
}
