/* player_body_size_get - Turns a player's body byte (height in 6 bits, build in 2 bits) into the two sizes his 3D body is drawn with on the pitch. */
#include "m2c_macros.h"
typedef unsigned char u8; typedef int s32;
typedef struct { s32 a; s32 b; } Pair32;
u8 *player_stats_get(u8);
s32 fixed_div(s32, s32);
s32 fixed_mul(s32, s32);
Pair32 player_body_size_get(u8 id) {
    Pair32 r;
    u8 v; s32 t;
    v = player_stats_get(id)[4];
    t = (v >> 6) * 0x170 + 0xD99;
    r.b = fixed_div((v & 0x3F) * 0x15D8 + 0xCCCCC, 0xFC962);
    r.a = fixed_mul(r.b, t);
    return r;
}
s32 player_const_16(void) { return 0x10; }
