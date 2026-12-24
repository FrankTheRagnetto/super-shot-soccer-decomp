/* special_followup_fx_get - Tells which effect routine and setting play as the follow-up effect of a special shot (two columns; the game always asks for the second). */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef unsigned short u16;
typedef struct { s8 x, y; } V;
extern V D_800D5B3C[][2];
V special_followup_fx_get(u16 i, u8 f) {
    if (f) {
        return D_800D5B3C[i][1];
    }
    return D_800D5B3C[i][0];
}
