/* heading_turn_limited - Turns a direction slowly toward a wanted direction, or says no if the wanted direction is outside the allowed range. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct {
    u8 pad[0x80];
    s16 angle;
} S8003C058;

s32 func_8004CB38(s16, s16);
s32 func_8004CB70(s16, s16);

s32 func_8003C058(S8003C058 *arg0, s16 arg1, s16 arg2) {
    if (arg1 < (s16)func_8004CB38(0, arg2)) {
        func_8004CB70(arg0->angle, arg2);
        return 1;
    }
    if ((s16)func_8004CB38(arg0->angle, arg2) < 0xD) {
        arg0->angle = arg2;
    } else if (func_8004CB70(arg0->angle, arg2) < 0) {
        arg0->angle += 0xD;
    } else {
        arg0->angle -= 0xD;
    }
    return 0;
}
