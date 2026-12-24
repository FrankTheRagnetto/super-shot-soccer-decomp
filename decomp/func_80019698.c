/* roster_swap_team0 - Swaps two players in team 0's 20-man squad list (squad set-up screen). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct { u8 b[8]; } Rec8;

extern Rec8 D_800FA298[];

void roster_swap_team0(s32 arg0, s32 arg1) {
    Rec8 tmp;
    tmp = D_800FA298[arg0];
    D_800FA298[arg0] = D_800FA298[arg1];
    D_800FA298[arg1] = tmp;
}

