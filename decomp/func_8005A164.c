/* line_intersect_unused - Finds the point where two straight lines meet; only used by a helper the game never calls. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"
s32 fixed_mul(s32, s32);
s32 fixed_div(s32, s32);

void line_intersect_unused(s32 *a, s32 *b, s32 *out) {
    s32 d0;
    s32 d1;

    d0 = fixed_mul(a[0], b[1]);
    d1 = fixed_mul(b[0], a[1]);
    if (d0 != d1) {
        out[0] = fixed_div(fixed_mul(a[1], b[2]) + fixed_mul(b[1], a[2]), d1 - d0);
        out[1] = fixed_div(fixed_mul(a[0], b[2]) + fixed_mul(b[0], a[2]), d0 - d1);
    }
}
