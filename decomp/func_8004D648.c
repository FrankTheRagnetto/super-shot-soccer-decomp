/* obj_jump_to_point_in_frames - Sends an object to a point so it arrives in N frames, with an optional jump height. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"
typedef struct { s32 a; s32 b; s32 c; } Arg1;
s16 angle_from_point(void *, s32, s32);
s32 obj_dist2_to_point(void *, s32, s32);
s32 SquareRoot0_v3(s32);

void obj_jump_to_point_in_frames(u8 *arg0, Arg1 *arg1, u8 arg2) {
    s32 v;
    s32 t;

    M2C_FIELD(arg0, s16 *, 4) = angle_from_point(arg0, arg1->a, arg1->b);
    v = ((SquareRoot0_v3(obj_dist2_to_point(arg0, arg1->a, arg1->b)) << 12) + 0x800) / arg2;
    if (v > 0x4B000) {
        v = 0x4B000;
    }
    M2C_FIELD(arg0, s32 *, 0x30) = v;
    M2C_FIELD(arg0, s32 *, 0x2C) = v;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    t = arg1->c;
    if (t > 0) {
        t = t / (s32)((u32)(arg2 * arg2 + arg2) >> 1);
        M2C_FIELD(arg0, s32 *, 0x28) = t;
        M2C_FIELD(arg0, s32 *, 0x24) = t * arg2;
    }
}
