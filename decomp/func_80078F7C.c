/* player_speed_get_8f7c - Works out a player's top running speed from his speed rating and his team's strength level, so he runs at the right pace on the pitch. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"
typedef struct { s32 a, b; } Pair;
typedef struct { Pair p; s32 c; } Trip;
typedef struct { u8 pad[8]; u8 idx; } Info;
extern Pair D_800DC178;
extern s32 D_800DC180[];
extern s32 D_800D1DD4[];
extern u8 D_800F0E84;
extern u8 D_800F0E8C;
Info *player_stats_get();
s32 fixed_mul();

Trip player_speed_get_8f7c(u8 arg1) {
    Trip t;
    u8 s;
    Info *info;
    u8 i;

    if (arg1 < 11) {
        s = D_800F0E84;
    } else {
        s = D_800F0E8C;
    }
    info = player_stats_get(arg1);
    i = info->idx;
    t.p = D_800DC178;
    t.c = fixed_mul(D_800D1DD4[s], D_800DC180[i]);
    return t;
}
