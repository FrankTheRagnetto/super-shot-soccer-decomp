/* roster_condition_drift - Between competition matches moves each of the player's 20 squad members' day-form one step up or down by chance (kept 0-4). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 a, b, c, d, e, f, g; s8 h; } S;
extern S D_800FA298[];
u32 rand_byte(void);

void roster_condition_drift(void) {
    s32 i;
    s32 v;
    for (i = 0; i < 20; i++) {
        v = D_800FA298[i].h;
        if (rand_byte() > 0x80) {
            v++;
        } else {
            v--;
        }
        if (v < 0) {
            v = 0;
        }
        if (v >= 5) {
            v = 4;
        }
        D_800FA298[i].h = v;
    }
}
