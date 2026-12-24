/* group_simulate_match - Decides the result of a match between two computer teams: team strength plus a random 0-15, higher wins. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800D0810[];
s32 rand(void);
void group_set_result_teams(s32, s32, s32);

void group_simulate_match(s32 arg0, s32 arg1) {
    s32 a = D_800D0810[arg0] + (rand() & 0xF);
    s32 b = D_800D0810[arg1] + (rand() & 0xF);
    s32 r;
    if (b < a) {
        r = 0;
    } else if (a < b) {
        r = 1;
    } else {
        r = 2;
    }
    group_set_result_teams(arg0, arg1, r);
}
