/* kick_charge_start - Starts a team's kick-charge meter for this player at zero and shows its little blue bar; holding the button then fills it (up to 16) to make his kick faster and higher. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 a; u8 b; u8 c; } S;
extern S D_80102CA4[];

void kick_charge_start(u8 arg0) {
    s32 i = arg0 >= 11;
    D_80102CA4[i].a = arg0;
    D_80102CA4[i].c = 15;
    D_80102CA4[i].b = 0;
}
