/* start_speed_for_distance - Works out the starting speed needed to cover a distance in N frames while slowing down by a set amount each frame (for timed ball touches). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
#include "m2c_macros.h"

typedef struct {
    u8 pad0[0x18];
    s32 x18;
    s32 x1C;
    s32 x20;
    s32 x24;
    u8 pad28[8];
    s32 x30;
    s32 x34;
    u8 pad38[0xC8];
} Obj8004D7DC;


s32 fixed_mul(s32);

s32 start_speed_for_distance(s32 arg0, s32 arg1, u16 arg2) {
    s32 ret;

    if (arg0 > 0) {
        ret = (arg0 + fixed_mul((((arg2 - 1) * arg2) / 2) << 12)) / arg2;
    } else {
        ret = 0;
    }
    return ret;
}

