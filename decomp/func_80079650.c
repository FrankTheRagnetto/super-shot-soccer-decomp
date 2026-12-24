/* player_position_get - Tells the playing position of a player in a team's line-up (0 = goalkeeper, then 1-3 for the outfield roles). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

s32 func_80079650(s32 arg0, s32 arg1) {
    return M2C_FIELD(func_800795C0(arg0 & 0xFF, arg1 & 0xFF), u8 *, 1) & 0xF;
}
