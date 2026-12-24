/* ball_path_cross_goal_line - Works out where the ball's flight will cross the player's own goal line and, if that is within the goal mouth reach, sets it as the goalkeeper's spot to get to. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct {
    u8 pad0[4];
    s16 angle;
    u8 pad6[0x12];
    s32 x;
    s32 z;
    u8 pad20[0xE0];
} Obj;

extern Obj D_800F7D28[];

s32 func_80026070(u8);
s32 rsin(s32);
s32 rcos_v3(s32);
s32 func_80075D48(s32, s32);
s32 func_80075D9C(s32, s32);

s32 func_800868E4(u8 *arg0, u8 arg1, s32 arg2, s32 arg3) {
    s32 pos;
    s32 s;
    s32 d;
    s32 t;

    if (func_80026070(arg1) == 0) {
        pos = arg2;
    } else {
        pos = -arg2;
    }
    pos -= D_800F7D28[23].x;
    s = -func_80075D48(rsin(D_800F7D28[23].angle), 0x1000);
    d = (pos ^ s) & 0x80000000;
    if (s != 0) {
        if (d == 0) {
            t = func_80075D9C(pos, s);
            d = t < 0 ? -t : t;
            s = -rcos_v3(D_800F7D28[23].angle);
            s *= d;
            pos += D_800F7D28[23].x;
            s += D_800F7D28[23].z;
            if ((s < 0 ? -s : s) < arg3) {
                *(s32 *)(arg0 + 0x8C) = pos;
                *(s32 *)(arg0 + 0x90) = s;
                return 0;
            }
        } else {
            return -1;
        }
    }
    return -1;
}
