/* heading_turn_limited - Turns a direction slowly toward a wanted direction, or says no if the wanted direction is outside the allowed range. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct {
    u8 pad[0x80];
    s16 angle;
} S8003C058;

s32 angle_diff(s16, s16);
s32 angle_sub_signed(s16, s16);

s32 heading_turn_limited(S8003C058 *arg0, s16 arg1, s16 arg2) {
    if (arg1 < (s16)angle_diff(0, arg2)) {
        angle_sub_signed(arg0->angle, arg2);
        return 1;
    }
    if ((s16)angle_diff(arg0->angle, arg2) < 0xD) {
        arg0->angle = arg2;
    } else if (angle_sub_signed(arg0->angle, arg2) < 0) {
        arg0->angle += 0xD;
    } else {
        arg0->angle -= 0xD;
    }
    return 0;
}
