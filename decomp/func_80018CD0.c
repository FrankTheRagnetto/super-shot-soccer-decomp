/* next_opponent - Tells the player's next Cup opponent: from his group in the first 3 rounds, from the bracket afterwards. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
void group_opponent_on_matchday(s32, s32);
void knockout_opponent(s32, s32);

void next_opponent(s32 arg0, s32 arg1) {
    if (arg1 < 3) {
        group_opponent_on_matchday(arg0, arg1);
    } else {
        knockout_opponent(arg0, arg1);
    }
}
