/* player_stat_05_scaled - Turns byte 5 of a player's record (the fourth rating shown on the player screen) into a 115-255 value; nothing in the game calls it. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800DC0D8[];
extern u8 *func_80079490(s32);

u8 func_80078EE0(u8 arg0) {
    u8 *p = func_80079490(arg0);
    return D_800DC0D8[p[5]];
}
