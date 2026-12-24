/* control_release_team0 - Gives a team-0 player back to the computer: goalkeeper behaviour for player 0, normal behaviour otherwise. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#include "m2c_macros.h"
#define NULL 0
typedef struct { u16 flags; u8 unk2; u8 unk3; u8 pad[252]; } E;
extern E D_800F7D28[];
void control_release_team0(u8 arg0) {
    if (arg0 == 0) {
        D_800F7D28[0].unk3 = 4;
    } else {
        D_800F7D28[arg0].unk3 = 2;
    }
    D_800F7D28[arg0].flags &= 0xFFF8;
}
