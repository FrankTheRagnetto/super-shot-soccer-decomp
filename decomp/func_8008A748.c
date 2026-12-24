/* team_attitude_update_unused - Unused copy that only re-picks both teams' attitude from score and match time; nothing in the game calls it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void team_attitude_update_unused(void) {
    team_attitude_update();
}
