/* player_rating_b - Gives the second ability rating on the player data screen: byte 8 for field players, the average of dive reach and jump reach for goalkeepers. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

u8 player_rating_b(s32 arg0, s32 arg1) {
    s32 temp_s0;
    s32 temp_s1;
    u8 temp_s3;
    u8 var_v0;
    void *temp_s2;

    temp_s1 = arg0 & 0xFF;
    temp_s0 = arg1 & 0xFF;
    temp_s2 = lineup_player_stats_get(temp_s1, temp_s0);
    temp_s3 = M2C_FIELD(temp_s2, u8 *, 8);
    var_v0 = temp_s3;
    if (player_position_get(temp_s1, temp_s0) == 0) {
        var_v0 = ((s32) (M2C_FIELD(temp_s2, u8 *, 0x11) + M2C_FIELD(temp_s2, u8 *, 0x12) + 1) >> 1) & 0xFF;
    }
    return var_v0;
}
