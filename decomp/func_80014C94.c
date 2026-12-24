/* load_both_team_data_call - Just loads the data files of the two teams playing (wrapper used by the match loader). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void load_both_team_data_call(void) {
    load_both_team_data();
}
