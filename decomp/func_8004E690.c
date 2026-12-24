/* most_advanced_teammate_x - Gives how far up the pitch the most advanced team-mate of a player stands, so the computer won't try a move from level with him inside the box. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct {
    u8 pad[0x18];
    s32 unk18;
    u8 pad2[0x100 - 0x1C];
} Unk800F7D28;
extern Unk800F7D28 D_800F7D28[];
extern s32 most_advanced_teammate_find(u8, s32);

s32 most_advanced_teammate_x(u8 arg0) {
    s32 i = most_advanced_teammate_find(arg0, 0);
    return D_800F7D28[i].unk18;
}
