/* special_pass_receiver_pos - Gives the pitch position of the team-mate receiving the ball in the pass special (kind 8), so its effect can be drawn on him. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

typedef struct { s32 a; s32 b; } Pair8;
typedef struct { u8 pad0[3]; u8 idx; u8 pad4[2]; } Ent6;
typedef struct { u8 pad0[0x18]; Pair8 p; u8 pad20[0xE0]; } Ent100;

extern Ent100 D_800F7D28[];
extern u8 D_800FC374;
extern Ent6 D_80102850[];

void special_pass_receiver_pos(Pair8 *arg0) {
    s32 i = D_800FC374 != 8;
    u8 j = D_80102850[i].idx;
    arg0->a = D_800F7D28[j].p.a; arg0->b = D_800F7D28[j].p.b;
}
