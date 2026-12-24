/* squad_swap_players - Swaps two players in a team's match squad of 20. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct { u8 b[8]; } Rec8;

extern Rec8 D_800FA338[][20];

void squad_swap_players(s32 arg0, s32 arg1, s32 arg2) {
    Rec8 tmp;
    tmp = D_800FA338[arg0][arg1];
    D_800FA338[arg0][arg1] = D_800FA338[arg0][arg2];
    D_800FA338[arg0][arg2] = tmp;
}
