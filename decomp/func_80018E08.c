/* knockout_init16 - Starts the 16-team Knockout competition with the 16 teams just drawn. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#include "m2c_macros.h"
#define NULL 0
void knockout_init(s32, s32 *);
void knockout_init16(s32 arg0, s32 *arg1) {
    s32 buf[16];
    s32 i;
    if (arg1 != NULL) {
        for (i = 0; i < 16; i++) {
            buf[i] = arg1[i];
        }
    }
    knockout_init(0x10, buf);
}
