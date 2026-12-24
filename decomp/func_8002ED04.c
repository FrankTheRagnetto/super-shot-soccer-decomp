/* controlled_player_move_loop - Behaviour 8, the player currently in control: every frame he moves by the with-ball rules if he has the ball, otherwise by the without-ball rules, until his behaviour changes. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800F0F42;

void controlled_player_move_loop(void *arg0, s32 arg1) {
    s32 temp_s1;

    temp_s1 = arg1 & 0xFF;
    if (M2C_FIELD(arg0, u8 *, 3) == 8) {
        do {
            if (D_800F0F42 == temp_s1) {
                M2C_FIELD(arg0, s32 *, 0xCC) = 1;
                controlled_move_with_ball(arg0, temp_s1);
            } else {
                M2C_FIELD(arg0, s32 *, 0xCC) = 2;
                controlled_move_without_ball(arg0, temp_s1);
            }
        } while (M2C_FIELD(arg0, u8 *, 3) == 8);
    }
    M2C_FIELD(arg0, u8 *, 2) = (u8) M2C_FIELD(arg0, u8 *, 3);
}
